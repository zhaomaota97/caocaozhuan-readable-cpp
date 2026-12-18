/* Ghidra pseudocode, not original source. Address: 00435991 */

undefined1 __cdecl FUN_00435991(byte *param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  if ((*param_1 < DAT_004b422c) && (param_1[1] < DAT_004b422d)) {
    iVar2 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
    uVar1 = *(undefined1 *)(iVar2 + 0x640 + (uint)*param_1 + (uint)param_1[1] * (uint)DAT_004b422c);
  }
  else {
    uVar1 = 0xff;
  }
  return uVar1;
}

