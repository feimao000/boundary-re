// PdataExport.java - create functions from .pdata boundaries and export decompiled C
// usage: -postScript PdataExport.java <pdata.tsv> <outDir> <minSize> <startIdx> <limit>
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.util.*;

public class PdataExport extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        String tsv = a[0], outDir = a[1];
        int minSize = Integer.parseInt(a[2]);
        int start = Integer.parseInt(a[3]);
        int limit = Integer.parseInt(a[4]);
        new File(outDir).mkdirs();

        List<long[]> fs = new ArrayList<>();
        try (BufferedReader br = new BufferedReader(new FileReader(tsv))) {
            String ln = br.readLine();
            while ((ln = br.readLine()) != null) {
                String[] p = ln.split("\t");
                if (p.length < 3) continue;
                long s = Long.parseLong(p[0].replace("0x",""),16);
                long e = Long.parseLong(p[1].replace("0x",""),16);
                if (e - s >= minSize) fs.add(new long[]{s, e});
            }
        }
        println("candidates(>= " + minSize + "): " + fs.size());

        DecompInterface ifc = new DecompInterface();
        ifc.setOptions(new DecompileOptions());
        ifc.openProgram(currentProgram);
        long base = currentProgram.getImageBase().getOffset();
        AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
        FunctionManager fm = currentProgram.getFunctionManager();

        int done=0, ok=0, fail=0, skip=0;
        for (int i = start; i < fs.size() && done < limit; i++) {
            long s = fs.get(i)[0], e = fs.get(i)[1];
            File out = new File(outDir, String.format("FUN_%x.cpp", s));
            if (out.exists()) { skip++; continue; }
            Address ad = sp.getAddress(base + s);
            Function f = fm.getFunctionAt(ad);
            if (f == null) { try { f = createFunction(ad, String.format("FUN_%x", s)); } catch (Exception ex) {} }
            String status, body;
            if (f == null) { body = "// UNKNOWN: cannot create function\n"; status="NOFUNC"; fail++; }
            else {
                try {
                    DecompileResults r = ifc.decompileFunction(f, 120, monitor);
                    if (r != null && r.decompileCompleted() && r.getDecompiledFunction() != null) {
                        body = r.getDecompiledFunction().getC(); status="OK"; ok++;
                    } else { body="// UNKNOWN: decompile failed\n"; status="FAIL"; fail++; }
                } catch (Exception ex) { body="// UNKNOWN: "+ex.getMessage()+"\n"; status="FAIL"; fail++; }
            }
            try (PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)))) {
                pw.println("// RVA: 0x" + Long.toHexString(s) + "  size: " + (e-s));
                pw.println("// source: decompiled (Ghidra " + getGhidraVersion() + "), NOT original; local names lost");
                pw.println();
                pw.print(body);
            } catch (Exception ex) {}
            done++;
            if (done % 200 == 0) println("progress " + done + " ok=" + ok + " fail=" + fail + " skip=" + skip);
            if (monitor.isCancelled()) break;
        }
        println("PdataExport DONE done=" + done + " ok=" + ok + " fail=" + fail + " skip=" + skip);
    }
}