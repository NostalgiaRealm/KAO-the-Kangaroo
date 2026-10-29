// Analysis-database correction only; the executable bytes are never patched.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.data.*;
import ghidra.program.model.symbol.SourceType;
public class FixKaoStackProbe extends GhidraScript {
 public void run() throws Exception {
  Function probe=getFunctionAt(toAddr(0x4b3b20));
  probe.setName("__chkstk",SourceType.USER_DEFINED);
  probe.setCallFixup("alloca_probe");
  Function move=getFunctionAt(toAddr(0x423820));
  DataType fp=new PointerDataType(FloatDataType.dataType);
  Parameter[] parameters={new ParameterImpl("result",fp,currentProgram),
   new ParameterImpl("radius",FloatDataType.dataType,currentProgram),
   new ParameterImpl("height",FloatDataType.dataType,currentProgram),
   new ParameterImpl("step",FloatDataType.dataType,currentProgram),
   new ParameterImpl("bottom",FloatDataType.dataType,currentProgram),
   new ParameterImpl("current",fp,currentProgram),new ParameterImpl("previous",fp,currentProgram),
   new ParameterImpl("flags",UnsignedIntegerDataType.dataType,currentProgram),
   new ParameterImpl("callback",new PointerDataType(VoidDataType.dataType),currentProgram)};
  move.replaceParameters(Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS,true,SourceType.USER_DEFINED,parameters);
  println("Set __chkstk alloca_probe fixup and nine source-call movement arguments");
 }
}
