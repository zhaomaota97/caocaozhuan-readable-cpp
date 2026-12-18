/* Ghidra pseudocode, not original source. Address: 00479954 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_00479954(uint param_1)

{
  uint local_8;
  
  for (local_8 = 0; local_8 < 0x200; local_8 = local_8 + 1) {
    *(undefined4 *)(&DAT_004b6cf0 + local_8 * 4) = 0xffff;
  }
  DAT_004b7504 = 0;
  _DAT_004b6cf0 = param_1;
  _DAT_004b6cf4 = 0xffff;
  FUN_00479728(param_1);
  return;
}

