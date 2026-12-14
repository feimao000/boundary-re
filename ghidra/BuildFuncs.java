// BuildFuncs.java - disassemble .text, then create functions at validated candidate starts
// usage: -postScript BuildFuncs.java <candidates.tsv> <outFunctions.tsv>
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class BuildFuncs extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        String candFile = a[0], outFile = a[1];
        long base = currentProgram.getImageBase().getOffset();
        AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();

        // 1) 反汇编 .text
        List<AddressRange> ranges = new ArrayList<>();
        for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
            if (b.isExecute() && b.isInitialized()) ranges.add(new AddressRangeImpl(b.getStart(), b.getEnd()));
        }
        AddressSet set = new AddressSet();
        for (AddressRange r : ranges) set.add(r);
        println("executable ranges: " + ranges.size());
        DisassembleCommand cmd = new DisassembleCommand(set, null, true);
        cmd.applyTo(currentProgram, monitor);
        println("disassembly done, instructions in .text: " + currentProgram.getListing().getNumInstructions());

        // 2) 读候选
        List<Long> cands = new ArrayList<>();
        try (BufferedReader br = new BufferedReader(new FileReader(candFile))) {
            String ln = br.readLine();
            while ((ln = br.readLine()) != null) {
                ln = ln.trim(); if (ln.isEmpty()) continue;
                try { cands.add(Long.parseLong(ln.replace("0x",""), 16)); } catch (Exception e) {}
            }
        }
        Collections.sort(cands);
        println("candidates: " + cands.size());

        // 3) 在指令边界上建函数
        Listing lst = currentProgram.getListing();
        FunctionManager fm = currentProgram.getFunctionManager();
        int created = 0, skippedMid = 0, skippedInsn = 0, skippedIn = 0;
        for (long rva : cands) {
            Address ad = sp.getAddress(base + rva);
            if (lst.getInstructionAt(ad) == null) { skippedInsn++; continue; }
            if (fm.getFunctionContaining(ad) != null) { skippedIn++; continue; }
            try { createFunction(ad, null); created++; } catch (Exception e) { skippedMid++; }
            if (created % 5000 == 0) println("created " + created);
            if (monitor.isCancelled()) break;
        }
        println("functions created=" + created + " noInsn=" + skippedInsn + " insideExisting=" + skippedIn + " failed=" + skippedMid);

        // 4) 导出
        try (PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(outFile), 1<<20))) {
            pw.println("name\tentry\tsize\tis_thunk\tis_external");
            int n = 0;
            for (Function f : fm.getFunctions(true)) {
                pw.printf("%s\t0x%X\t%d\t%d\t%d%n", f.getName(),
                    f.getEntryPoint().getOffset() - base, f.getBody().getNumAddresses(),
                    f.isThunk()?1:0, f.isExternal()?1:0);
                n++;
            }
            println("exported functions: " + n);
        }
    }
}