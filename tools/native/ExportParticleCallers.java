import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;
public class ExportParticleCallers extends GhidraScript {
 public void run() throws Exception {
  PrintWriter out=new PrintWriter(getScriptArgs()[0]);out.println("# Original particle dispatcher static callers");
  for(long target:new long[]{0x477a10,0x4764e0,0x401d6b})for(Reference ref:getReferencesTo(toAddr(target))){
   Function function=getFunctionContaining(ref.getFromAddress());
   out.println("\n## call "+ref.getFromAddress()+" target "+Long.toHexString(target)+" in "+(function==null?"unknown":function.getEntryPoint()+" "+function.getName()));
   Instruction instruction=getInstructionAt(ref.getFromAddress());ArrayList<Instruction> rows=new ArrayList<>();
   for(int i=0;i<20&&instruction!=null;i++){rows.add(instruction);instruction=instruction.getPrevious();}
   Collections.reverse(rows);for(Instruction row:rows)out.println(row.getAddress()+": "+row.toString());
  }out.close();
 }
}
