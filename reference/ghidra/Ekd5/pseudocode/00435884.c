/* Ghidra pseudocode, not original source. Address: 00435884 */

byte __cdecl FUN_00435884(byte *param_1)

{
  byte bVar1;
  int iVar2;
  
  if ((*param_1 < DAT_004b422c) && (param_1[1] < DAT_004b422d)) {
    iVar2 = FUN_0047fa40(&DAT_004aeb38,0xc80,0,4);
    bVar1 = *(byte *)(iVar2 + (uint)*param_1 + (uint)param_1[1] * (uint)DAT_004b422c);
    if (0x72 < bVar1) {
      bVar1 = 0xff;
    }
  }
  else {
    bVar1 = 0xff;
  }
  return bVar1;
}

