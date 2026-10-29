// Target-only recovery/export in a COPY of a previously verified project.
// Never scans, patches bytes, clears code/data, or reruns global analysis.
// @category Kao.FullGame
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.pcode.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.io.*;
import java.util.*;

public class ExportReviewedSupplement extends GhidraScript {
    private Path out;
    private static String cell(Object v) { return String.valueOf(v).replace('\t',' ').replace('\n',' ').replace('\r',' '); }
    private static String hex(byte[] values) { StringBuilder b = new StringBuilder(); for (byte v:values) b.append(String.format("%02x",v&255)); return b.toString(); }
    private static String sha(Path path) throws Exception { return hex(MessageDigest.getInstance("SHA-256").digest(Files.readAllBytes(path))); }
    private static String ranges(AddressSetView body) { StringJoiner s = new StringJoiner(";"); for (AddressRange r:body) s.add(r.getMinAddress()+"-"+r.getMaxAddress()); return s.toString(); }
    private PrintWriter writer(String file) throws Exception { return new PrintWriter(Files.newBufferedWriter(out.resolve(file),StandardCharsets.UTF_8,StandardOpenOption.CREATE_NEW)); }
    private Map<String,String> memoryHashes() throws Exception {
        Map<String,String> result = new TreeMap<>();
        for (MemoryBlock block:currentProgram.getMemory().getBlocks()) {
            if (!block.isInitialized()) continue;
            MessageDigest hash = MessageDigest.getInstance("SHA-256"); byte[] buffer = new byte[65536];
            for (long offset=0;offset<block.getSize();) {
                int count=(int)Math.min(buffer.length,block.getSize()-offset);
                if (currentProgram.getMemory().getBytes(block.getStart().add(offset),buffer,0,count)!=count) throw new IOException("Short memory read");
                hash.update(buffer,0,count);offset+=count;
            }
            result.put(block.getStart()+"\t"+block.getName()+"\t"+block.getSize(),hex(hash.digest()));
        }
        return result;
    }
    private Map<Address,String> existingBodies() {
        Map<Address,String> result=new TreeMap<>();
        FunctionIterator it=currentProgram.getFunctionManager().getFunctions(true);
        while(it.hasNext()) { Function f=it.next();result.put(f.getEntryPoint(),ranges(f.getBody())); }
        return result;
    }
    @Override public void run() throws Exception {
        String[] args=getScriptArgs();
        if(args.length!=4) throw new IllegalArgumentException("ExportReviewedSupplement.java SHA256 ENTRIES_TSV EXPECTED_INSTRUCTIONS_TSV NEW_OUTPUT");
        if(!args[0].equals(currentProgram.getExecutableSHA256())) throw new IOException("Original executable SHA256 mismatch");
        Path entries=Paths.get(args[1]), instructions=Paths.get(args[2]);out=Paths.get(args[3]);
        if(Files.exists(out)) throw new IOException("Output already exists");
        LinkedHashMap<Address,String[]> seeds=new LinkedHashMap<>();
        for(String line:Files.readAllLines(entries,StandardCharsets.UTF_8)) {
            if(line.startsWith("address\t")||line.isBlank())continue;
            String[] row=line.split("\t",3);Address at=toAddr(row[0]);
            if(row.length!=3||row[2].isBlank()||seeds.put(at,row)!=null||getFunctionContaining(at)!=null) throw new IOException("Invalid/new-entry ownership: "+line);
            MemoryBlock b=currentProgram.getMemory().getBlock(at);
            if(b==null||!b.isExecute()||!b.isInitialized())throw new IOException("Non-code entry "+at);
        }
        if(seeds.isEmpty())throw new IOException("Empty allowlist");
        Map<Address,AddressSet> expectedBodies=new TreeMap<>();Map<Address,String[]> expectedInstructions=new TreeMap<>();
        for(Address a:seeds.keySet())expectedBodies.put(a,new AddressSet());
        for(String line:Files.readAllLines(instructions,StandardCharsets.UTF_8)) {
            if(line.startsWith("function\t")||line.isBlank())continue;
            String[] row=line.split("\t",4);Address entry=toAddr(row[0]),at=toAddr(row[1]);
            if(row.length!=4||!seeds.containsKey(entry)||expectedInstructions.put(at,row)!=null||!row[2].matches("(?:[0-9a-f]{2})+"))throw new IOException("Invalid instruction allowlist");
            byte[] b=new byte[row[2].length()/2];currentProgram.getMemory().getBytes(at,b);
            if(!hex(b).equals(row[2]))throw new IOException("Source byte mismatch "+at);
            for(int i=0;i<b.length;i++)if(getFunctionContaining(at.add(i))!=null)throw new IOException("Existing function overlap "+at);
            expectedBodies.get(entry).add(at,at.add(b.length-1));
        }
        Map<Address,String> before=existingBodies();Map<String,String> memoryBefore=memoryHashes();
        Files.createDirectories(out.resolve("functions"));Files.createDirectories(out.resolve("assembly"));
        try(PrintWriter w=writer("STARTED.tsv")) {
            w.println("input_sha256\tentries_sha256\tinstructions_sha256\texisting_functions\ttargeted_entries");
            w.println(args[0]+"\t"+sha(entries)+"\t"+sha(instructions)+"\t"+before.size()+"\t"+seeds.size());
        }
        try(PrintWriter recovery=writer("recovery.tsv")) {
            recovery.println("address\tname\tbody_bytes\tbody_ranges\tstatus");
            for(Map.Entry<Address,String[]> seed:seeds.entrySet()) {
                Address at=seed.getKey();
                if(getInstructionAt(at)==null&&!disassemble(at))throw new IOException("Cannot disassemble "+at);
                Function f=createFunction(at,seed.getValue()[1]);
                if(f==null)throw new IOException("Cannot create function "+at);
                if(!new AddressSet(f.getBody()).equals(expectedBodies.get(at)))throw new IOException("Body differs from independent CFG for "+at+": "+ranges(f.getBody())+" expected "+ranges(expectedBodies.get(at)));
                recovery.println(at+"\t"+cell(f.getName())+"\t"+f.getBody().getNumAddresses()+"\t"+ranges(f.getBody())+"\tcreated_exact_body");recovery.flush();
            }
        }
        for(Map.Entry<Address,String[]> item:expectedInstructions.entrySet()) {
            Instruction i=getInstructionAt(item.getKey());
            if(i==null||!hex(i.getBytes()).equals(item.getValue()[2]))throw new IOException("Disassembly differs from independent byte boundaries "+item.getKey());
            Function f=getFunctionContaining(item.getKey());
            if(f==null||!f.getEntryPoint().equals(toAddr(item.getValue()[0])))throw new IOException("Instruction ownership mismatch");
        }
        DecompInterface decompiler=new DecompInterface();decompiler.openProgram(currentProgram);
        int succeeded=0;
        try(PrintWriter index=writer("functions.tsv");PrintWriter asm=writer("assembly.tsv");PrintWriter origins=writer("pcode_origins.tsv");PrintWriter all=writer("supplement.c")) {
            index.println("address\tname\tstatus\tbody_ranges\tbody_bytes\tc_file\tasm_file\tmessage");
            asm.println("function\taddress\tbytes\tinstruction");
            origins.println("function\taddress\tinside_function\tinside_executable\trecorded_owner");
            for(Address at:seeds.keySet()) {
                Function f=getFunctionAt(at);String cFile="functions/"+at+".c",asmFile="assembly/"+at+".asm";
                try(PrintWriter listing=writer(asmFile)) {
                    for(InstructionIterator it=currentProgram.getListing().getInstructions(f.getBody(),true);it.hasNext();) {
                        Instruction i=it.next();String row=at+"\t"+i.getAddress()+"\t"+hex(i.getBytes())+"\t"+cell(i);
                        asm.println(row);listing.println(row);
                    }
                }
                DecompileResults result=decompiler.decompileFunction(f,45,monitor);
                if(!result.decompileCompleted()||result.getDecompiledFunction()==null)throw new IOException("Target decompilation failed "+at+": "+result.getErrorMessage());
                String code=result.getDecompiledFunction().getC();if(code==null||code.isBlank())throw new IOException("Empty C "+at);
                String header="/* Original installed-kao.exe SHA256 "+args[0]+"\n * Target-only supplemental entry "+at+"; body "+ranges(f.getBody())+"\n * Inspection pseudocode; identifiers/signatures may be inferred. Original bytes unchanged.\n */\n";
                try(PrintWriter c=writer(cFile)){c.print(header);c.print(code);}all.print(header);all.println(code);
                if(result.getHighFunction()!=null) {
                    Set<Address> locations=new TreeSet<>();Iterator<PcodeOpAST> it=result.getHighFunction().getPcodeOps();
                    while(it.hasNext())locations.add(it.next().getSeqnum().getTarget());
                    for(Address location:locations) {
                        MemoryBlock b=currentProgram.getMemory().getBlock(location);Function owner=getFunctionContaining(location);
                        origins.println(at+"\t"+location+"\t"+f.getBody().contains(location)+"\t"+(b!=null&&b.isExecute())+"\t"+(owner==null?"":owner.getEntryPoint()));
                    }
                }
                index.println(at+"\t"+cell(f.getName())+"\tdecompiled\t"+ranges(f.getBody())+"\t"+f.getBody().getNumAddresses()+"\t"+cFile+"\t"+asmFile+"\t"+cell(result.getErrorMessage()));index.flush();succeeded++;
            }
        } finally {decompiler.dispose();}
        Map<Address,String> after=existingBodies();
        for(Map.Entry<Address,String> entry:before.entrySet())if(!entry.getValue().equals(after.get(entry.getKey())))throw new IOException("Existing function body changed "+entry.getKey());
        if(after.size()!=before.size()+seeds.size())throw new IOException("Unexpected extra function creation");
        Map<String,String> memoryAfter=memoryHashes();if(!memoryBefore.equals(memoryAfter))throw new IOException("Memory bytes changed");
        try(PrintWriter w=writer("memory-unchanged.tsv")) {w.println("start\tname\tlength\tsha256_before\tsha256_after");for(String key:memoryBefore.keySet())w.println(key+"\t"+memoryBefore.get(key)+"\t"+memoryAfter.get(key));}
        try(PrintWriter w=writer("COMPLETE.tsv")) {
            w.println("input_sha256\tentries_sha256\tinstructions_sha256\tprior_functions\ttargeted_functions\tdecompiled\texpected_instructions\texisting_bodies_unchanged\tmemory_unchanged");
            w.println(args[0]+"\t"+sha(entries)+"\t"+sha(instructions)+"\t"+before.size()+"\t"+seeds.size()+"\t"+succeeded+"\t"+expectedInstructions.size()+"\ttrue\ttrue");
        }
        println("TARGETED SUPPLEMENT COMPLETE: "+succeeded+" entries; prior bodies and all initialized memory unchanged.");
    }
}
