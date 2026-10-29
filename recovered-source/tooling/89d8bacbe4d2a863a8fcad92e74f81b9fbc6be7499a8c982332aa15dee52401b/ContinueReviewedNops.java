// Continue an existing function past an exact original NOP run. No byte edits.
// @category Kao.FullGame
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.io.*;
import java.util.*;

public class ContinueReviewedNops extends GhidraScript {
    private byte[] unhex(String text) throws IOException {
        if ((text.length() & 1) != 0 || !text.matches("[0-9a-fA-F]+")) throw new IOException("Invalid exact byte proof");
        byte[] result = new byte[text.length() / 2];
        for (int n = 0; n < result.length; n++) result[n] = (byte)Integer.parseInt(text.substring(n * 2, n * 2 + 2), 16);
        return result;
    }
    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 3) throw new IOException("ContinueReviewedNops.java INPUT_SHA256 REVIEWED_TSV NEW_AUDIT_TSV");
        if (!args[0].equalsIgnoreCase(currentProgram.getExecutableSHA256())) throw new IOException("Wrong input SHA256");
        Path manifest = Paths.get(args[1]);
        String hash = HexFormat.of().formatHex(MessageDigest.getInstance("SHA-256").digest(Files.readAllBytes(manifest)));
        List<String[]> rows = new ArrayList<>();
        Set<Address> owners = new HashSet<>();
        for (String line : Files.readAllLines(manifest, StandardCharsets.UTF_8)) {
            if (line.isBlank() || line.startsWith("#") || line.startsWith("owner\t")) continue;
            String[] fields = line.split("\t", 6);
            if (fields.length != 6 || fields[5].isBlank()) throw new IOException("Expected owner, previous, continuation, required_target, expected_bytes, evidence");
            Address owner = toAddr(fields[0]), previous = toAddr(fields[1]), continuation = toAddr(fields[2]), target = toAddr(fields[3]);
            Function f = getFunctionAt(owner); Instruction prior = getInstructionAt(previous);
            byte[] expected = unhex(fields[4]);
            if (!owners.add(owner) || f == null || !f.getBody().contains(previous) || prior == null
                || !prior.getMnemonicString().equalsIgnoreCase("NOP") || prior.getLength() != 1
                || !continuation.equals(previous.add(1)) || !continuation.equals(prior.getFallThrough()))
                throw new IOException("Continuation lacks exact existing sequential NOP predecessor");
            if (target.compareTo(continuation) <= 0 || target.subtract(previous) + 1 != expected.length || expected.length > 256
                || expected[expected.length - 1] == (byte)0x90 || !Arrays.equals(expected, getBytes(previous, expected.length)))
                throw new IOException("Invalid or changed exact NOP-run proof");
            for (int n = 0; n < expected.length; n++) {
                Address at = previous.add(n);
                var block = currentProgram.getMemory().getBlock(at);
                if (block == null || !block.isInitialized() || !block.isExecute()) throw new IOException("Continuation outside initialized executable memory");
                Function other = getFunctionContaining(at);
                if (other != null && !other.getEntryPoint().equals(owner)) throw new IOException("Continuation belongs to another function");
                Data data = getDataContaining(at);
                if (data != null && data.isDefined()) throw new IOException("Continuation would reinterpret defined data");
                if (n < expected.length - 1 && expected[n] != (byte)0x90) throw new IOException("Intervening byte is not NOP");
            }
            rows.add(fields);
        }
        try (PrintWriter audit = new PrintWriter(Files.newBufferedWriter(Paths.get(args[2]), StandardCharsets.UTF_8, StandardOpenOption.CREATE_NEW))) {
            audit.println("owner\tprevious\tcontinuation\trequired_target\tstatus\tbody_bytes_before\tbody_bytes_after\tinput_sha256\tmanifest_sha256\tevidence");
            for (String[] fields : rows) {
                monitor.checkCancelled();
                Function f = getFunctionAt(toAddr(fields[0])); long before = f.getBody().getNumAddresses();
                Address continuation = toAddr(fields[2]), target = toAddr(fields[3]);
                if (getInstructionAt(continuation) == null && !disassemble(continuation)) throw new IOException("Continuation disassembly failed");
                if (getInstructionAt(target) == null || !CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor)
                    || !f.getBody().contains(target)) throw new IOException("Required sequential target remains outside owner");
                if (!Arrays.equals(unhex(fields[4]), getBytes(toAddr(fields[1]), unhex(fields[4]).length))) throw new IOException("Bytes changed");
                audit.println(String.join("\t", fields[0], fields[1], fields[2], fields[3], "continued", Long.toString(before),
                    Long.toString(f.getBody().getNumAddresses()), args[0], hash, fields[5].replace('\n',' ').replace('\r',' ')));
                audit.flush();
            }
        }
        println("Continued " + rows.size() + " exact reviewed sequential NOP runs; no new functions or byte patches.");
    }
}
