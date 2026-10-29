// Establish only the explicitly evidenced entry in an owned raw DOS analysis view.
// @category Kao.FullGame
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;
import java.math.BigInteger;
public class PrepareRawView extends GhidraScript {
    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 3 || !args[0].equalsIgnoreCase(currentProgram.getExecutableSHA256()))
            throw new IllegalArgumentException("PrepareRawView.java EXPECTED_SHA ENTRY_ADDRESS ENTRY_NAME");
        Address entry = toAddr(args[1]);
        MemoryBlock block = currentProgram.getMemory().getBlock(entry);
        if (block == null || !block.isInitialized()) throw new IllegalArgumentException("Entry outside raw view");
        block.setExecute(true);
        // Each view uses a normalized CS=0 coordinate basis. The original far
        // segment transfer is represented by the separately attributed view.
        var cs = currentProgram.getRegister("CS");
        if (cs != null) currentProgram.getProgramContext().setValue(cs, block.getStart(), block.getEnd(), BigInteger.ZERO);
        currentProgram.getSymbolTable().addExternalEntryPoint(entry);
        if (!disassemble(entry)) throw new IllegalArgumentException("Cannot disassemble evidenced raw entry");
        var function = getFunctionAt(entry);
        if (function == null) function = createFunction(entry, args[2]);
        if (function == null) throw new IllegalArgumentException("Cannot define evidenced raw entry");
        function.setName(args[2], SourceType.USER_DEFINED);
        println("Prepared explicit raw entry " + entry + "; no bytes changed; far-segment behavior remains separately bounded.");
    }
}
