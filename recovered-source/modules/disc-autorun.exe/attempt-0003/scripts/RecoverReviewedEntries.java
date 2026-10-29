// Analyst-reviewed function entries only. No scanning, heuristic renaming or byte patches.
// @category Kao.FullGame
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.mem.MemoryBlock;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.io.*;
import java.util.*;

public class RecoverReviewedEntries extends GhidraScript {
    private static String clean(Object value) {
        return String.valueOf(value).replace('\t', ' ').replace('\n', ' ').replace('\r', ' ');
    }
    private static String sha(Path path) throws Exception {
        byte[] bytes = MessageDigest.getInstance("SHA-256").digest(Files.readAllBytes(path));
        StringBuilder result = new StringBuilder();
        for (byte value : bytes) result.append(String.format("%02x", value & 255));
        return result.toString();
    }
    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 3) throw new IllegalArgumentException(
            "RecoverReviewedEntries.java EXPECTED_INPUT_SHA256 REVIEWED_TSV NEW_AUDIT_TSV");
        if (!args[0].equalsIgnoreCase(currentProgram.getExecutableSHA256()))
            throw new IOException("Program input SHA256 differs from reviewed input");
        Path manifest = Paths.get(args[1]), output = Paths.get(args[2]);
        List<String[]> seeds = new ArrayList<>();
        Set<Address> seen = new HashSet<>();
        for (String line : Files.readAllLines(manifest, StandardCharsets.UTF_8)) {
            if (line.isBlank() || line.startsWith("#") || line.startsWith("address\t")) continue;
            String[] fields = line.split("\t", 3);
            if (fields.length != 3 || fields[2].isBlank())
                throw new IOException("Each entry needs address, analyst label and concrete evidence");
            Address at = toAddr(fields[0]);
            MemoryBlock block = currentProgram.getMemory().getBlock(at);
            if (!seen.add(at) || block == null || !block.isExecute() || !block.isInitialized())
                throw new IOException("Duplicate or non-executable reviewed entry: " + at);
            Function owner = getFunctionContaining(at);
            if (owner != null && !owner.getEntryPoint().equals(at))
                throw new IOException("Reviewed entry lies inside existing function " + owner.getEntryPoint());
            seeds.add(fields);
        }
        try (PrintWriter audit = new PrintWriter(Files.newBufferedWriter(output, StandardCharsets.UTF_8,
                StandardOpenOption.CREATE_NEW))) {
            audit.println("address\tstatus\tname\tbody_bytes\tinput_sha256\tmanifest_sha256\tevidence");
            String manifestHash = sha(manifest);
            for (String[] seed : seeds) {
                monitor.checkCancelled();
                Address at = toAddr(seed[0]);
                Function function = getFunctionAt(at);
                String status = "existing";
                if (function == null) {
                    if (getInstructionAt(at) == null && !disassemble(at)) {
                        audit.println(at + "\tdisassembly_failed\t\t0\t" + args[0] + "\t" + manifestHash + "\t" + clean(seed[2]));
                        audit.flush();
                        throw new IOException("Cannot disassemble reviewed entry: " + at);
                    }
                    function = createFunction(at, seed[1].isBlank() ? null : seed[1]);
                    status = "created";
                    if (function == null) {
                        audit.println(at + "\tfunction_creation_failed\t\t0\t" + args[0] + "\t" + manifestHash + "\t" + clean(seed[2]));
                        audit.flush();
                        throw new IOException("Cannot create reviewed function: " + at);
                    }
                }
                audit.println(at + "\t" + status + "\t" + clean(function.getName()) + "\t" + function.getBody().getNumAddresses()
                    + "\t" + args[0] + "\t" + manifestHash + "\t" + clean(seed[2]));
                audit.flush();
            }
        }
        println("Reviewed entry recovery finished; " + seeds.size() + " entries; executable bytes unchanged.");
    }
}
