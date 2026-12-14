// PhaseB.java - 符号驱动反编译（以 thunk RVA 为准，每个 UFunction 一个独立入口）
// 用法: -postScript PhaseB.java <symbols.tsv> <outDir> [startIndex] [limit]
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.Address;
import java.io.*;
import java.util.*;

public class PhaseB extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        String tsv = a[0], outDir = a[1];
        int start = (a.length > 2) ? Integer.parseInt(a[2]) : 0;
        int limit = (a.length > 3) ? Integer.parseInt(a[3]) : Integer.MAX_VALUE;
        new File(outDir).mkdirs();

        List<String[]> rows = new ArrayList<>();
        try (BufferedReader br = new BufferedReader(new FileReader(tsv))) {
            String line; br.readLine();
            while ((line = br.readLine()) != null) {
                String[] p = line.split("\t", -1);
                if (p.length >= 5 && !p[3].isEmpty()) rows.add(p);
            }
        }
        println("rows with thunk rva: " + rows.size());
        DecompInterface ifc = new DecompInterface();
        ifc.setOptions(new DecompileOptions());
        ifc.openProgram(currentProgram);
        long imageBase = currentProgram.getImageBase().getOffset();
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter idx = new PrintWriter(new BufferedWriter(new FileWriter(new File(outDir, "_index_b.tsv"), true)));
        int done = 0, created = 0, ok = 0, fail = 0;
        for (int i = start; i < rows.size() && done < limit; i++) {
            String[] p = rows.get(i);
            String cls = p[0], method = p[1], thunkS = p[3], natS = p[4];
            long rva = Long.parseLong(thunkS.replace("0x", ""), 16);
            Address addr = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(imageBase + rva);
            Function f = fm.getFunctionAt(addr);
            if (f == null) { try { f = createFunction(addr, method); created++; } catch (Exception e) { } }
            if (f == null) { fail++; idx.println("0x" + Long.toHexString(rva) + "\tNOFUNC\t" + cls + "\t" + method); done++; continue; }
            String safeCls = cls.replaceAll("[^A-Za-z0-9_.]", "_");
            String safeM = method.replaceAll("[^A-Za-z0-9_]", "_");
            File dir = new File(outDir, safeCls); dir.mkdirs();
            File out = new File(dir, safeM + "__" + Long.toHexString(rva) + ".cpp");
            if (out.exists()) { done++; continue; }
            String status; String body;
            try {
                DecompileResults res = ifc.decompileFunction(f, 120, monitor);
                if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                    body = res.getDecompiledFunction().getC(); status = "OK"; ok++;
                } else { body = "// UNKNOWN: decompile failed\n"; status = "FAIL"; fail++; }
            } catch (Exception e) { body = "// UNKNOWN: " + e.getMessage() + "\n"; status = "FAIL"; fail++; }
            try (PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)))) {
                pw.println("// class: " + cls);
                pw.println("// method: " + method);
                pw.println("// thunk RVA: " + thunkS + "   native RVA: " + (natS.isEmpty() ? "UNKNOWN" : natS));
                pw.println("// 来源: 反编译 (Ghidra " + getGhidraVersion() + ") — 非原始代码；局部变量名原版已丢失");
                pw.println();
                pw.print(body);
            } catch (Exception e) { }
            idx.println("0x" + Long.toHexString(rva) + "\t" + status + "\t" + cls + "\t" + method);
            done++;
            if (done % 200 == 0) { idx.flush(); println("progress " + done + " ok=" + ok + " fail=" + fail); }
            if (monitor.isCancelled()) break;
        }
        idx.close();
        println("PhaseB DONE done=" + done + " created=" + created + " ok=" + ok + " fail=" + fail);
    }
}