// ExportDecompiled.java - export every Ghidra-identified function as one .cpp
// usage: -postScript ExportDecompiled.java <outDir> [maxFuncs] [startIdx]
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.util.*;

public class ExportDecompiled extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        String outDir = (a.length > 0) ? a[0] : "src";
        int max = (a.length > 1) ? Integer.parseInt(a[1]) : Integer.MAX_VALUE;
        new File(outDir).mkdirs();
        DecompInterface ifc = new DecompInterface();
        ifc.setOptions(new DecompileOptions());
        ifc.openProgram(currentProgram);
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter idx = new PrintWriter(new BufferedWriter(new FileWriter(new File(outDir, "_index.tsv"), true)));
        int n = 0, ok = 0, fail = 0, skip = 0;
        for (Function f : fm.getFunctions(true)) {
            if (n >= max) break;
            if (f.isThunk() || f.isExternal()) { skip++; continue; }
            n++;
            long rva = f.getEntryPoint().getOffset() - currentProgram.getImageBase().getOffset();
            String ns = (f.getParentNamespace() != null) ? f.getParentNamespace().getName(true) : "_global";
            String safeNs = ns.replaceAll("[^A-Za-z0-9_.]", "_");
            String safeName = f.getName().replaceAll("[^A-Za-z0-9_]", "_");
            File dir = new File(outDir, safeNs); dir.mkdirs();
            File out = new File(dir, safeName + "__" + Long.toHexString(rva & 0xffffffffL) + ".cpp");
            if (out.exists()) continue;
            String status, body;
            try {
                DecompileResults res = ifc.decompileFunction(f, 120, monitor);
                if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                    body = res.getDecompiledFunction().getC(); status = "OK"; ok++;
                } else { body = "// UNKNOWN: decompile failed\n"; status = "FAIL"; fail++; }
            } catch (Exception e) { body = "// UNKNOWN: " + e.getMessage() + "\n"; status = "FAIL"; fail++; }
            try (PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)))) {
                pw.println("// function: " + f.getName());
                pw.println("// RVA: 0x" + Long.toHexString(rva & 0xffffffffL) + "  size: " + f.getBody().getNumAddresses());
                pw.println("// namespace: " + ns);
                pw.println("// source: decompiled (Ghidra " + getGhidraVersion() + ") - NOT original code; local names lost");
                pw.println();
                pw.print(body);
            } catch (Exception e) { }
            idx.println("0x" + Long.toHexString(rva & 0xffffffffL) + "\t" + f.getName() + "\t" + f.getBody().getNumAddresses() + "\t" + status);
            if (n % 500 == 0) { idx.flush(); println("progress " + n + " ok=" + ok + " fail=" + fail); }
            if (monitor.isCancelled()) break;
        }
        idx.close();
        println("ExportDecompiled DONE n=" + n + " ok=" + ok + " fail=" + fail + " skipped=" + skip);
    }
}