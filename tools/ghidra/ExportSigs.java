// Headless: one line per function, for cross-version matching (tools/xver.py):
// entry \t size \t mnemonic-hash \t calls(comma, in address order) \t strings(\x1f-separated) \t big immediates(comma)
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.Address;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.scalar.Scalar;
import java.io.PrintWriter;
import java.util.*;

public class ExportSigs extends GhidraScript {
    @Override
    public void run() throws Exception {
        Listing L = currentProgram.getListing();
        try (PrintWriter w = new PrintWriter(getScriptArgs()[0])) {
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                StringBuilder mn = new StringBuilder();
                List<String> calls = new ArrayList<>(), strs = new ArrayList<>(), imms = new ArrayList<>();
                for (Instruction in : L.getInstructions(f.getBody(), true)) {
                    mn.append(in.getMnemonicString()).append(' ');
                    for (Reference r : in.getReferencesFrom()) {
                        if (r.getReferenceType().isCall()) {
                            Function t = getFunctionAt(r.getToAddress());
                            calls.add(r.getToAddress().toString());
                        } else if (r.getReferenceType().isData()) {
                            Data d = L.getDataAt(r.getToAddress());
                            if (d != null && d.hasStringValue()) {
                                Object v = d.getValue();
                                if (v != null) strs.add(v.toString().replace('\t', ' ').replace('\n', ' ').replace('\r', ' ').replace('\u001f', ' '));
                            }
                        }
                    }
                    for (int i = 0; i < in.getNumOperands(); i++)
                        for (Object o : in.getOpObjects(i))
                            if (o instanceof Scalar) {
                                long v = ((Scalar) o).getUnsignedValue();
                                if (v > 0x1000 && (v < 0x400000 || v > 0x1000000)) imms.add(Long.toHexString(v));
                            }
                }
                w.printf("%s\t%d\t%08x\t%s\t%s\t%s%n", f.getEntryPoint(), f.getBody().getNumAddresses(),
                         mn.toString().hashCode(), String.join(",", calls), String.join("\u001f", strs), String.join(",", imms));
            }
        }
    }
}
