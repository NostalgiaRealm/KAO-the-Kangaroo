// Define/decompile table-only entry points missed by the first automatic analysis.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
public class ExportSelectedKao extends GhidraScript {
 public void run() throws Exception {
  String[] args=getScriptArgs(); String out=args[0];
  DecompInterface d=new DecompInterface(); d.openProgram(currentProgram);
  for(int i=1;i<args.length&&!monitor.isCancelled();i++) {
   var address=toAddr(Long.parseLong(args[i],16));
   Function f=getFunctionAt(address);
   if(f==null) { disassemble(address); f=createFunction(address,null); }
   if(f==null) { println("Cannot define "+address); continue; }
   DecompileResults r=d.decompileFunction(f,45,monitor);
   if(r.decompileCompleted()) {
    PrintWriter p=new PrintWriter(new File(out,address.toString()+".c"));
    p.println("// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754");
    p.println("// Ghidra generated pseudocode; noncompilable; not original source. Function "+address);
    p.println(r.getDecompiledFunction().getC()); p.close();
   }
  } d.dispose();
 }
}
