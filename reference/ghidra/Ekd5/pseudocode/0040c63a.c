/* Ghidra pseudocode, not original source. Address: 0040c63a */

int __fastcall FUN_0040c63a(int param_1)

{
  int iVar1;
  undefined3 uVar2;
  
  if (*(byte *)(param_1 + 0x11) < 0x12) {
    iVar1 = (int)(uint)*(byte *)(param_1 + 0x11) >> 1;
  }
  else {
    uVar2 = (undefined3)((uint)param_1 >> 8);
    if (*(byte *)(param_1 + 0x11) < 0x3f) {
      iVar1 = CONCAT31(uVar2,9);
    }
    else {
      iVar1 = CONCAT31(uVar2,10);
    }
  }
  return iVar1;
}

