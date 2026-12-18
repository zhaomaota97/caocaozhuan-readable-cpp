/* Ghidra pseudocode, not original source. Address: 0047d1ca */

void __cdecl FUN_0047d1ca(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_004bd044;
  (&DAT_004b88b8)[DAT_004bd044] = param_1;
  if (param_1 < 4) {
    (&DAT_004b8278)[iVar1] = 0xf >> (3U - (char)param_1 & 0x1f);
  }
  return;
}

