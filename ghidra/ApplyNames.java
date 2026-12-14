// ApplyNames.java
// @category Boundary
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.symbol.SourceType;
import java.io.BufferedReader;
import java.io.FileReader;

public class ApplyNames extends GhidraScript {
    static String clean(String s) {
        StringBuilder b = new StringBuilder();
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (Character.isLetterOrDigit(c) || c == '_') b.append(c);
            else b.append('_');
        }
        String r = b.toString();
        if (r.length() == 0 || Character.isDigit(r.charAt(0))) r = "F_" + r;
        return r;
    }
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String path = args.length > 0 ? args[0] : null;
        if (path == null) { println("usage: ApplyNames.java <names.tsv>"); return; }
        long base = currentProgram.getImageBase().getOffset();
        FunctionManager fm = currentProgram.getFunctionManager();
        BufferedReader br = new BufferedReader(new FileReader(path));
        String line; int applied = 0, skipped = 0;
        while ((line = br.readLine()) != null) {
            if (line.startsWith("#")) continue;
            String[] p = line.split("\t");
            if (p.length < 2) continue;
            long rva;
            try { rva = Long.decode(p[0]); } catch (Exception e) { continue; }
            Address addr = toAddr(base + rva);
            Function f = fm.getFunctionAt(addr);
            if (f == null) { skipped++; continue; }
            try {
                f.setName(clean(p[1]), SourceType.USER_DEFINED);
                applied++;
            } catch (Exception e) { skipped++; }
        }
        br.close();
        println("APPLIED=" + applied + " SKIPPED=" + skipped);
    }
}