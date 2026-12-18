/* Ghidra pseudocode, not original source. Address: 0040be92 */

undefined * __cdecl FUN_0040be92(byte param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x68) {
    puVar1 = &DAT_004a1140 + (uint)param_1 * 0x19;
  }
  else {
    puVar1 = (undefined *)0x0;
  }
  return puVar1;
}

