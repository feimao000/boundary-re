// DumpFunctions.java - 导出全部函数清单（A 阶段）
// 用法: -postScript DumpFunctions.java <out.tsv>
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import java.io.*;
import java.util.*;

public class DumpFunctions extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String out = (args.length > 0) ? args[0] : "functions.tsv";
        FunctionManager fm = currentProgram.getFunctionManager();
        int n = 0, thunks = 0, ext = 0;
        try (PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out), 1 << 20))) {
            pw.println("name\tentry\tsize\tis_thunk\tis_external\tnamespace\tparam_count\tcc\tfile");
            for (Function f : fm.getFunctions(true)) {
                long ep = f.getEntryPoint().getOffset();
                long sz = f.getBody().getNumAddresses();
                boolean t = f.isThunk(), e = f.isExternal();
                if (t) thunks++;
                if (e) ext++;
                String ns = (f.getParentNamespace() != null) ? f.getParentNamespace().getName(true) : "";
                String cc = (f.getCallingConvention() != null) ? f.getCallingConvention().getName() : "";
                pw.printf("%s\t0x%X\t%d\t%d\t%d\t%s\t%d\t%s\t%s%n",
                    f.getName(), ep, sz, t ? 1 : 0, e ? 1 : 0, ns, f.getParameterCount(), cc,
                    currentProgram.getName());
                n++;
            }
        }
        println("DumpFunctions: wrote " + n + " functions (thunks=" + thunks + ", external=" + ext + ") to " + out);
    }
}
