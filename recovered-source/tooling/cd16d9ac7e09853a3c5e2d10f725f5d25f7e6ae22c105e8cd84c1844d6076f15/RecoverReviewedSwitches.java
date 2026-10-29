// Reconnect exact original switch-table destinations; never scan or patch bytes.
// @category Kao.FullGame
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.io.*;
import java.util.*;

public class RecoverReviewedSwitches extends GhidraScript {
    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 3) throw new IllegalArgumentException("RecoverReviewedSwitches.java INPUT_SHA256 REVIEWED_TSV NEW_AUDIT_TSV");
        if (!args[0].equalsIgnoreCase(currentProgram.getExecutableSHA256())) throw new IOException("Wrong input SHA256");
        String manifestSha = HexFormat.of().formatHex(MessageDigest.getInstance("SHA-256").digest(Files.readAllBytes(Paths.get(args[1]))));
        List<String[]> edges = new ArrayList<>();
        LinkedHashMap<Address,Long> owners = new LinkedHashMap<>();
        for (String line : Files.readAllLines(Paths.get(args[1]), StandardCharsets.UTF_8)) {
            if (line.isBlank() || line.startsWith("#") || line.startsWith("owner\t")) continue;
            String[] fields = line.split("\t", 4);
            if (fields.length != 4 || fields[3].isBlank()) throw new IOException("Expected owner, branch, target, evidence");
            Address owner = toAddr(fields[0]), branch = toAddr(fields[1]), target = toAddr(fields[2]);
            Function f = getFunctionAt(owner);
            Instruction jump = getInstructionAt(branch);
            if (f == null || !f.getBody().contains(branch) || jump == null || !jump.getFlowType().isComputed() || !jump.getFlowType().isJump())
                throw new IOException("Reviewed branch must be a computed jump in its declared function");
            var block = currentProgram.getMemory().getBlock(target);
            if (block == null || !block.isInitialized() || !block.isExecute()) throw new IOException("Target not executable");
            Function other = getFunctionContaining(target);
            if (other != null && !other.getEntryPoint().equals(owner)) throw new IOException("Target belongs to another function");
            owners.putIfAbsent(owner, f.getBody().getNumAddresses()); edges.add(fields);
        }
        try (PrintWriter audit = new PrintWriter(Files.newBufferedWriter(Paths.get(args[2]), StandardCharsets.UTF_8, StandardOpenOption.CREATE_NEW))) {
            audit.println("owner\tbranch\ttarget\tstatus\tbody_bytes_before\tbody_bytes_after\tevidence\tinput_sha256\tmanifest_sha256");
            for (String[] edge : edges) {
                monitor.checkCancelled(); Address target = toAddr(edge[2]);
                if (getInstructionAt(target) == null && !disassemble(target)) throw new IOException("Cannot decode reviewed switch target " + target);
                currentProgram.getReferenceManager().addMemoryReference(toAddr(edge[1]), target, RefType.COMPUTED_JUMP, SourceType.USER_DEFINED, 0);
            }
            for (Address owner : owners.keySet()) {
                Function f = getFunctionAt(owner);
                if (!CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor)) throw new IOException("Cannot recompute reviewed function body " + owner);
            }
            for (String[] edge : edges) {
                Function f = getFunctionAt(toAddr(edge[0]));
                if (!f.getBody().contains(toAddr(edge[2]))) throw new IOException("Reviewed target remains outside body " + edge[2]);
                audit.println(String.join("\t", edge[0], edge[1], edge[2], "included", owners.get(toAddr(edge[0])).toString(),
                    Long.toString(f.getBody().getNumAddresses()), edge[3].replace('\n',' ').replace('\r',' '), args[0].toLowerCase(Locale.ROOT), manifestSha));
                audit.flush();
            }
        }
        println("Reconnected " + edges.size() + " reviewed switch edges in " + owners.size() + " functions; no original bytes changed.");
    }
}
