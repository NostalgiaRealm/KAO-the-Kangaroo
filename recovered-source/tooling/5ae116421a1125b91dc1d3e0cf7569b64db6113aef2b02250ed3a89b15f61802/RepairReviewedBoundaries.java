// Exact analyst-reviewed analysis-unit repair only. Never modifies bytes.
// @category Kao.FullGame
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.mem.MemoryBlock;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.io.*;
import java.util.*;

public class RepairReviewedBoundaries extends GhidraScript {
    private static byte[] unhex(String text) throws IOException {
        if ((text.length() & 1) != 0 || !text.matches("[0-9a-fA-F]+")) throw new IOException("Invalid exact byte proof");
        byte[] bytes = new byte[text.length() / 2];
        for (int n = 0; n < bytes.length; n++) bytes[n] = (byte)Integer.parseInt(text.substring(n * 2, n * 2 + 2), 16);
        return bytes;
    }
    private static String sha(Path path) throws Exception {
        StringBuilder text = new StringBuilder();
        for (byte value : MessageDigest.getInstance("SHA-256").digest(Files.readAllBytes(path))) text.append(String.format("%02x", value & 255));
        return text.toString();
    }
    private static String clean(String text) { return text.replace('\t', ' ').replace('\n', ' ').replace('\r', ' '); }

    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 3) throw new IOException("RepairReviewedBoundaries.java EXPECTED_INPUT_SHA256 EXACT_TSV NEW_AUDIT_TSV");
        if (!args[0].equalsIgnoreCase(currentProgram.getExecutableSHA256())) throw new IOException("Program identity differs from reviewed source");
        Path manifest = Paths.get(args[1]), output = Paths.get(args[2]);
        List<String[]> repairs = new ArrayList<>();
        Set<Address> occupied = new HashSet<>();
        for (String line : Files.readAllLines(manifest, StandardCharsets.UTF_8)) {
            if (line.isBlank() || line.startsWith("#") || line.startsWith("start\t")) continue;
            String[] fields = line.split("\t", 7);
            if (fields.length != 7 || fields[6].isBlank()) throw new IOException("Required fields: start,end_inclusive,entry,expected_bytes,ascii_prefix_bytes,name,evidence");
            Address start = toAddr(fields[0]), end = toAddr(fields[1]), entry = toAddr(fields[2]);
            byte[] expected = unhex(fields[3]);
            int prefix = Integer.parseInt(fields[4]);
            if (end.compareTo(start) < 0 || end.subtract(start) + 1 != expected.length || expected.length > 256
                || entry.compareTo(start) < 0 || entry.compareTo(end) > 0 || prefix < 0 || prefix > entry.subtract(start))
                throw new IOException("Invalid bounded repair range");
            if (!Arrays.equals(expected, getBytes(start, expected.length))) throw new IOException("Exact source bytes differ at " + start);
            for (int n = 0; n < expected.length; n++) {
                Address at = start.add(n);
                MemoryBlock block = currentProgram.getMemory().getBlock(at);
                if (!occupied.add(at) || block == null || !block.isExecute() || !block.isInitialized()) throw new IOException("Overlapping/non-executable repair range");
                if (getFunctionContaining(at) != null) throw new IOException("Repair would touch an existing function body at " + at);
                CodeUnit unit = currentProgram.getListing().getCodeUnitContaining(at);
                if (unit != null && (unit.getMinAddress().compareTo(start) < 0 || unit.getMaxAddress().compareTo(end) > 0))
                    throw new IOException("Existing code unit crosses exact approved range at " + at);
            }
            if (prefix > 0) {
                boolean terminated = false;
                for (int n = 0; n < prefix; n++) {
                    int value = expected[n] & 255;
                    if (value == 0) terminated = true;
                    else if (terminated || value < 32 || value > 126) throw new IOException("Prefix is not exact printable ASCII plus NUL padding");
                }
                if (!terminated) throw new IOException("ASCII prefix lacks terminator");
            }
            repairs.add(fields);
        }
        try (PrintWriter audit = new PrintWriter(Files.newBufferedWriter(output, StandardCharsets.UTF_8, StandardOpenOption.CREATE_NEW))) {
            audit.println("start\tend_inclusive\tentry\tstatus\tinput_sha256\tmanifest_sha256\tevidence");
            String hash = sha(manifest);
            for (String[] fields : repairs) {
                monitor.checkCancelled();
                Address start = toAddr(fields[0]), end = toAddr(fields[1]), entry = toAddr(fields[2]);
                byte[] expected = unhex(fields[3]);
                int prefix = Integer.parseInt(fields[4]);
                clearListing(start, end);
                if (prefix > 0) createAsciiString(start, prefix);
                if (!disassemble(entry) || getInstructionAt(entry) == null) throw new IOException("Reviewed entry disassembly failed at " + entry);
                Instruction first = getInstructionAt(entry);
                if (first.getMaxAddress().compareTo(end) > 0) throw new IOException("First instruction crosses approved repair range");
                Function created = createFunction(entry, fields[5].isBlank() ? null : fields[5]);
                if (created == null || !created.getEntryPoint().equals(entry)) throw new IOException("Reviewed function creation failed at " + entry);
                if (!Arrays.equals(expected, getBytes(start, expected.length))) throw new IOException("Bytes changed during analysis-only repair");
                audit.println(start + "\t" + end + "\t" + entry + "\trepaired\t" + args[0] + "\t" + hash + "\t" + clean(fields[6]));
                audit.flush();
            }
        }
        println("Reviewed boundary repair finished; " + repairs.size() + " exact ranges; executable bytes unchanged.");
    }
}
