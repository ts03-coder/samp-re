// Exports every function: decompiled C + metadata as JSON lines to D:/samp.dll/export/functions.jsonl
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.*;
import java.io.*; import java.util.*;

public class ExportAll extends GhidraScript {
    static String js(String s) {
        if (s == null) return "null";
        final char BS = (char)92, Q = (char)34;
        StringBuilder b = new StringBuilder().append(Q);
        for (char c : s.toCharArray()) {
            if (c == Q || c == BS) b.append(BS).append(c);
            else if (c == 10) b.append(BS).append('n');
            else if (c == 9) b.append(BS).append('t');
            else if (c == 13) {}
            else if (c < 0x20) b.append(BS).append(String.format("u%04x", (int)c));
            else b.append(c);
        }
        return b.append(Q).toString();
    }
    @Override public void run() throws Exception {
        String out = getScriptArgs().length > 0 ? getScriptArgs()[0] : "D:/samp.dll/export";
        new File(out).mkdirs();
        DecompInterface d = new DecompInterface();
        DecompileOptions o = new DecompileOptions(); d.setOptions(o);
        d.toggleCCode(true); d.toggleSyntaxTree(false); d.setSimplificationStyle("decompile");
        d.openProgram(currentProgram);
        Listing L = currentProgram.getListing();
        ReferenceManager rm = currentProgram.getReferenceManager();
        try (Writer w = new OutputStreamWriter(new FileOutputStream(out + "/functions.jsonl"), "UTF-8")) {
            FunctionIterator it = L.getFunctions(true); int n = 0;
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next(); if (f.isThunk() || f.isExternal()) continue;
                StringBuilder callees = new StringBuilder(), callers = new StringBuilder(), strs = new StringBuilder();
                for (Function c : f.getCalledFunctions(monitor)) callees.append(js(c.getEntryPoint().toString() + "|" + c.getName(true))).append(",");
                for (Function c : f.getCallingFunctions(monitor)) callers.append(js(c.getEntryPoint().toString())).append(",");
                for (Address a : f.getBody().getAddresses(true)) {
                    for (Reference r : rm.getReferencesFrom(a)) {
                        Data dd = L.getDataAt(r.getToAddress());
                        if (dd != null && dd.hasStringValue()) strs.append(js(String.valueOf(dd.getValue()))).append(",");
                    }
                }
                DecompileResults res = d.decompileFunction(f, 60, monitor);
                String c = (res != null && res.decompileCompleted()) ? res.getDecompiledFunction().getC() : "/* decompile failed */";
                w.write("{\"ea\":" + js(f.getEntryPoint().toString()) + ",\"name\":" + js(f.getName(true)) +
                        ",\"size\":" + f.getBody().getNumAddresses() + ",\"cc\":" + js(f.getCallingConventionName()) +
                        ",\"sig\":" + js(f.getSignature().getPrototypeString()) +
                        ",\"callees\":[" + trim(callees) + "],\"callers\":[" + trim(callers) + "],\"strings\":[" + trim(strs) +
                        "],\"c\":" + js(c) + "}\n");
                if (++n % 500 == 0) println("exported " + n);
            }
            println("ExportAll: " + n + " functions");
        }
        // vtables / pointer tables in .rdata: runs of >=3 pointers to function starts
        try (Writer w = new OutputStreamWriter(new FileOutputStream(out + "/vtables.txt"), "UTF-8")) {
            MemoryBlockScan: {
                ghidra.program.model.mem.MemoryBlock b = currentProgram.getMemory().getBlock(".rdata");
                Address a = b.getStart(); List<String> run = new ArrayList<>(); Address runStart = null;
                while (a.compareTo(b.getEnd()) < 0) {
                    long v = currentProgram.getMemory().getInt(a) & 0xffffffffL;
                    Function f = null;
                    try { f = getFunctionAt(toAddr(v)); } catch (Exception e) {}
                    if (f != null) { if (run.isEmpty()) runStart = a; run.add(f.getName(true) + "@" + f.getEntryPoint()); }
                    else { if (run.size() >= 3) { w.write(runStart + " " + run.size() + "\n"); for (String s : run) w.write("    " + s + "\n"); } run.clear(); }
                    a = a.add(4);
                }
            }
        }
    }
    static String trim(StringBuilder b) { return b.length() > 0 ? b.substring(0, b.length() - 1) : ""; }
}
