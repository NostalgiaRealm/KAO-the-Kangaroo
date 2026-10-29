// Ghidra static evidence export. Original file is never executed or modified.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
public class ExportKao extends GhidraScript {
 public void run() throws Exception {
  String out=getScriptArgs()[0]; new File(out).mkdirs();
  DecompInterface d=new DecompInterface(); d.openProgram(currentProgram);
  PrintWriter idx=new PrintWriter(new File(out,"index.tsv"));
  var it=currentProgram.getFunctionManager().getFunctions(true);
  while(it.hasNext()&&!monitor.isCancelled()) {
   Function f=it.next(); String name=f.getEntryPoint().toString();
   idx.println(name+"\t"+f.getName()+"\t"+f.getBody().getNumAddresses());
   DecompileResults r=d.decompileFunction(f,45,monitor);
   if(r.decompileCompleted()) {
    PrintWriter p=new PrintWriter(new File(out,name+".c"));
    p.println("// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754");
    p.println("// Ghidra generated pseudocode; noncompilable; not original source. Function "+name);
    p.println(r.getDecompiledFunction().getC()); p.close();
   }
  } idx.close(); d.dispose();
 }
}
