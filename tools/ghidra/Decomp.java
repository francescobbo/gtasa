// Headless: print Ghidra's decompiled C for each address passed as script args.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.Function;

public class Decomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        DecompInterface d = new DecompInterface();
        d.openProgram(currentProgram);
        for (String a : getScriptArgs()) {
            Function f = getFunctionContaining(toAddr(a));
            if (f == null) { println("NOFUNC " + a); continue; }
            DecompileResults r = d.decompileFunction(f, 60, monitor);
            System.out.println("// ==== " + f.getEntryPoint() + " " + f.getName()
                + " size=" + f.getBody().getNumAddresses());
            System.out.println(r.decompileCompleted() ? r.getDecompiledFunction().getC() : "// FAILED " + r.getErrorMessage());
        }
    }
}
