/* Ghidra pseudocode, not original source. Address: 0042852f */

void __cdecl FUN_0042852f(ushort param_1)

{
  if (param_1 < 0x20) {
    DAT_00498070 = DAT_00498070 & ~(1 << ((byte)param_1 & 0x1f));
  }
  return;
}

