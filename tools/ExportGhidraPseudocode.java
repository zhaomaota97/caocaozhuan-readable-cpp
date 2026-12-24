// Export one decompiled source file and a function inventory for a module.
// @category caocao

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.util.HexFormat;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;

public class ExportGhidraPseudocode extends GhidraScript {
  @Override
  protected void run() throws Exception {
    String[] args = getScriptArgs();
    if (args.length != 1) {
      throw new IllegalArgumentException("expected output directory");
    }

    File output = new File(args[0]);
    File pseudocode = new File(output, "pseudocode");
    if (!pseudocode.isDirectory() && !pseudocode.mkdirs()) {
      throw new IllegalStateException("cannot create " + pseudocode);
    }

    DecompInterface decompiler = new DecompInterface();
    decompiler.toggleCCode(true);
    decompiler.toggleSyntaxTree(true);
    if (!decompiler.openProgram(currentProgram)) {
      throw new IllegalStateException(decompiler.getLastMessage());
    }

    try (PrintWriter inventory = new PrintWriter(new FileWriter(
        new File(output, "functions.tsv"), StandardCharsets.UTF_8))) {
      inventory.println("address\tname\tsize\tbody_bytes\tpseudocode_bytes\tpseudocode_sha256");
      FunctionIterator functions = currentProgram.getFunctionManager().getFunctions(true);
      while (functions.hasNext() && !monitor.isCancelled()) {
        Function function = functions.next();
        String address = function.getEntryPoint().toString();
        String name = function.getName();
        long size = function.getBody().getNumAddresses();
        DecompileResults result = decompiler.decompileFunction(function, 120, monitor);
        if (!result.decompileCompleted() || result.getDecompiledFunction() == null) {
          inventory.printf("%s\t%s\t%d\t-\t-\t-%n", address, name, size);
          continue;
        }

        String source = "/* Ghidra pseudocode, not original source. Address: " +
            address + " */\n\n" + result.getDecompiledFunction().getC();
        byte[] sourceBytes = source.getBytes(StandardCharsets.UTF_8);
        File target = new File(pseudocode, address.replace("0x", "") + ".c");
        try (FileWriter writer = new FileWriter(target, StandardCharsets.UTF_8)) {
          writer.write(source);
        }
        String digest = HexFormat.of().formatHex(
            MessageDigest.getInstance("SHA-256").digest(sourceBytes));
        inventory.printf("%s\t%s\t%d\t%d\t%d\t%s%n", address, name, size, size,
            sourceBytes.length, digest);
      }
    } finally {
      decompiler.dispose();
    }
  }
}
