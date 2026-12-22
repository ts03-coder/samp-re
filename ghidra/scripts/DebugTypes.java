import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.data.*;
import ghidra.program.model.symbol.*;
public class DebugTypes extends GhidraScript {
    @Override public void run() throws Exception {
        Function f = getFunctionAt(toAddr(0x1000b270L));
        println("fn " + f.getName(true) + " cc=" + f.getCallingConventionName() + " ns=" + f.getParentNamespace().getClass().getSimpleName());
        for (Parameter p : f.getParameters()) println("  param " + p.getName() + " : " + p.getDataType().getPathName() + " auto=" + p.isAutoParameter());
        java.util.List<DataType> l = new java.util.ArrayList<>();
        currentProgram.getDataTypeManager().findDataTypes("CNetGame", l);
        for (DataType d : l) println("  dt " + d.getPathName() + " len=" + d.getLength());
        currentProgram.getDataTypeManager().findDataTypes("CNetGameLayout", l);
        for (DataType d : l) println("  dt " + d.getPathName() + " len=" + d.getLength());
    }
}
