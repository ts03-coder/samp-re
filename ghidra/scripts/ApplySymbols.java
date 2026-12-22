// Applies D:/samp.dll/ghidra/symbols.csv : addr;Name::Space::name;func|data;comment
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.nio.file.*; import java.util.*;

public class ApplySymbols extends GhidraScript {
    @Override public void run() throws Exception {
        String path = getScriptArgs().length > 0 ? getScriptArgs()[0] : "D:/samp.dll/ghidra/symbols.csv";
        SymbolTable st = currentProgram.getSymbolTable();
        int ok = 0;
        for (String line : Files.readAllLines(Paths.get(path))) {
            String[] p = line.split(";", -1); if (p.length < 3) continue;
            Address a = toAddr(Long.parseLong(p[0], 16));
            String[] parts = p[1].split("::");
            Namespace ns = currentProgram.getGlobalNamespace();
            for (int i = 0; i < parts.length - 1; i++) {
                Namespace n = st.getNamespace(parts[i], ns);
                if (n == null) n = st.createNameSpace(ns, parts[i], SourceType.USER_DEFINED);
                ns = n;
            }
            String name = parts[parts.length - 1].replace("?", "_q");
            try {
                if (p[2].equals("func")) {
                    Function f = getFunctionAt(a);
                    if (f == null) { disassemble(a); f = createFunction(a, null); }
                    if (f != null) { f.setName(name, SourceType.USER_DEFINED); f.setParentNamespace(ns); }
                } else {
                    Symbol s = st.createLabel(a, name, ns, SourceType.USER_DEFINED);
                    s.setPrimary();
                }
                if (p.length > 3 && !p[3].isEmpty()) setPlateComment(a, p[3]);
                ok++;
            } catch (Exception e) { println("fail " + line + " : " + e.getMessage()); }
        }
        println("ApplySymbols: applied " + ok);
    }
}
