// Read-only references to both creators and every constructor they dispatch.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.*;
import java.io.*;
import java.util.*;
public class ExportParticleAudit extends GhidraScript {
 String q(String s){return "\""+s.replace("\\","\\\\").replace("\"","\\\"").replace("\n","\\n").replace("\r","\\r")+"\"";}
 public void run() throws Exception {
  String[] args=getScriptArgs();PrintWriter out=new PrintWriter(args[0]);
  out.println("{\"scope\":\"Ghidra references to dispatchers and constructors, recursively including entry jump thunks; function body references are not a dynamic reachability proof.\",\"targets\":[");
  for(int t=1;t<args.length;t++){
   if(t>1)out.println(",");long target=Long.parseLong(args[t],16);
   LinkedHashSet<Address> aliases=new LinkedHashSet<>();aliases.add(toAddr(target));
   boolean added;do {added=false;for(Address a:new ArrayList<>(aliases))for(Reference r:getReferencesTo(a)){
    Function f=getFunctionAt(r.getFromAddress());Instruction i=getInstructionAt(r.getFromAddress());
    if(f!=null&&i!=null&&i.getFlowType().isJump()&&aliases.add(f.getEntryPoint()))added=true;
   }}while(added);
   out.print("{\"target\":"+q(Long.toHexString(target))+",\"aliases\":[");boolean comma=false;
   for(Address a:aliases){if(comma)out.print(",");comma=true;out.print(q(a.toString()));}
   out.print("],\"references\":[");comma=false;
   for(Address a:aliases)for(Reference r:getReferencesTo(a)){
    if(aliases.contains(r.getFromAddress()))continue;
    if(comma)out.print(",");comma=true;
    Function f=getFunctionContaining(r.getFromAddress());
    out.print("{\"from\":"+q(r.getFromAddress().toString())+",\"target\":"+q(a.toString())+",\"type\":"+q(r.getReferenceType().toString())+",\"function\":"+(f==null?"null":q(f.getEntryPoint().toString()))+",\"context\":[");
    Instruction i=getInstructionAt(r.getFromAddress());ArrayList<Instruction> rows=new ArrayList<>();
    for(int n=0;n<22&&i!=null;n++){rows.add(i);i=i.getPrevious();}
    Collections.reverse(rows);boolean first=true;for(Instruction row:rows){if(!first)out.print(",");first=false;out.print(q(row.getAddress()+": "+row.toString()));}
    out.print("]}");
   }
   out.print("]}");
  }
  out.println("]}");out.close();
 }
}
