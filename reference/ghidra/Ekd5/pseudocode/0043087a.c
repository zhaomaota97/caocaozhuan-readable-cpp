/* Ghidra pseudocode, not original source. Address: 0043087a */

void __cdecl FUN_0043087a(byte *param_1,int param_2,int param_3)

{
  byte bVar1;
  uint local_14;
  uint local_10;
  
  for (local_10 = 0; local_10 < (uint)(param_2 * param_3); local_10 = local_10 + 1) {
    if (*param_1 != 0) {
      bVar1 = 0;
      for (local_14 = 0; local_14 < 3; local_14 = local_14 + 1) {
        bVar1 = bVar1 + (&DAT_00497770)[local_14 + (uint)*param_1 * 3];
      }
      *param_1 = (&DAT_004b1b28)[bVar1 / 3 + (bVar1 / 3) * 0x10 + (bVar1 / 3) * 0x100];
    }
    param_1 = param_1 + 1;
  }
  return;
}

