// Define explicitly proven embedded data in an owned analysis project only.
// @category Kao.FullGame
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.io.*;
import java.util.*;

public class DefineReviewedData extends GhidraScript {
    private static String clean(Object v) { return String.valueOf(v).replace('\t',' ').replace('\n',' ').replace('\r',' '); }
    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 3) throw new IllegalArgumentException("DefineReviewedData.java INPUT_SHA256 REVIEWED_TSV NEW_AUDIT_TSV");
        if (!args[0].equalsIgnoreCase(currentProgram.getExecutableSHA256())) throw new IOException("Wrong input SHA256");
        Path manifest = Paths.get(args[1]), output = Paths.get(args[2]);
        List<String[]> records = new ArrayList<>();
        for (String line : Files.readAllLines(manifest, StandardCharsets.UTF_8)) {
            if (line.isBlank() || line.startsWith("#") || line.startsWith("address\t")) continue;
            String[] fields = line.split("\t", 3);
            if (fields.length != 3 || fields[2].isBlank()) throw new IOException("Expected address, length, evidence");
            Address start = toAddr(fields[0]); int length = Integer.parseInt(fields[1]);
            if (length <= 0 || (length & 3) != 0) throw new IOException("Only explicit positive DWORD-array ranges supported");
            Address end = start.add(length - 1);
            if (!currentProgram.getMemory().contains(start, end)) throw new IOException("Range not mapped");
            Instruction containing = getInstructionContaining(start);
            if (containing != null && !containing.getAddress().equals(start)) throw new IOException("Reviewed data starts inside an instruction");
            InstructionIterator instructions = currentProgram.getListing().getInstructions(start, true);
            while (instructions.hasNext()) {
                Instruction instruction = instructions.next();
                if (instruction.getAddress().compareTo(end) > 0) break;
                if (getFunctionContaining(instruction.getAddress()) != null) throw new IOException("Reviewed data overlaps a function");
                if (instruction.getMaxAddress().compareTo(end) > 0) {
                    // A falsely decoded descriptor can consume adjacent INT3
                    // alignment. Permit only that exact, independently proven
                    // padding; clearListing removes the false code unit and the
                    // data definition below still covers only the reviewed data.
                    for (Address at = end.add(1); at.compareTo(instruction.getMaxAddress()) <= 0; at = at.add(1))
                        if ((currentProgram.getMemory().getByte(at) & 255) != 0xcc)
                            throw new IOException("Data boundary crosses non-INT3 bytes");
                }
            }
            if (getFunctionContaining(start) != null || getFunctionContaining(end) != null) throw new IOException("Reviewed data overlaps a function boundary");
            records.add(fields);
        }
        StringBuilder digest = new StringBuilder();
        for (byte b : MessageDigest.getInstance("SHA-256").digest(Files.readAllBytes(manifest))) digest.append(String.format("%02x", b & 255));
        try (PrintWriter audit = new PrintWriter(Files.newBufferedWriter(output, StandardCharsets.UTF_8, StandardOpenOption.CREATE_NEW))) {
            audit.println("address\tlength\tstatus\tinput_sha256\tmanifest_sha256\tevidence");
            for (String[] row : records) {
                monitor.checkCancelled(); Address start = toAddr(row[0]); int length = Integer.parseInt(row[1]);
                clearListing(start, start.add(length - 1));
                createData(start, new ArrayDataType(DWordDataType.dataType, length / 4, 4));
                audit.println(start + "\t" + length + "\tdefined_dword_array\t" + args[0] + "\t" + digest + "\t" + clean(row[2]));
                audit.flush();
            }
        }
        println("Defined " + records.size() + " reviewed data ranges; original bytes unchanged.");
    }
}
