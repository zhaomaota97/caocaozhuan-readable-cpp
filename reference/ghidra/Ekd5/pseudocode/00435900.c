/* Ghidra pseudocode, not original source. Address: 00435900 */

void __cdecl FUN_00435900(byte *param_1,byte param_2)

{
  char cVar1;
  int iVar2;
  
  if (0x72 < param_2) {
    param_2 = 0xff;
  }
  if ((param_2 < 0x73) && (param_2 != 0xff)) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
    if (cVar1 == '\x03') {
      param_2 = 0xff;
    }
  }
  iVar2 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
  *(byte *)(iVar2 + 0xc80 + (uint)*param_1 + (uint)param_1[1] * (uint)DAT_004b422c) = param_2;
  return;
}

