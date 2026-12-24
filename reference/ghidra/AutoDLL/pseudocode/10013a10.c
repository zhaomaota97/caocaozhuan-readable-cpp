/* Ghidra pseudocode, not original source. Address: 10013a10 */


void __cdecl FUN_10013a10(uint param_1)

{
  if (0 < DAT_1001f274) {
    if (((param_1 & 0x40) != 0) && (DAT_1001e8e4 != 0)) {
      MXCSR = param_1;
      return;
    }
    MXCSR = param_1 & 0xffffffbf;
  }
  return;
}

