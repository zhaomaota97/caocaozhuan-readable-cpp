/* Ghidra pseudocode, not original source. Address: 0047f9e2 */

int FUN_0047f9e2(uint param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  
  if (0x3fff < param_1) {
    uVar2 = param_1 >> 0xe;
    do {
      param_1 = param_1 - 0x4000;
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0);
  }
  for (; (param_3 != 0 && (param_2 < 4)); param_2 = param_2 + 1) {
    FUN_0047f96c();
    param_3 = param_3 + -1;
  }
  iVar1 = FUN_00480612();
  return iVar1 + param_1;
}

