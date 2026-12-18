/* Ghidra pseudocode, not original source. Address: 00470103 */

void __fastcall FUN_00470103(int param_1)

{
  byte bVar1;
  HWND pHVar2;
  undefined4 uVar4;
  uint uVar3;
  
  pHVar2 = GetDlgItem(*(HWND *)(param_1 + 4),0x415);
  FUN_0046280a((void *)(param_1 + 0x2c),pHVar2);
  bVar1 = FUN_00472c70((int)(&DAT_004a1140 + *(int *)(param_1 + 0x24) * 0x19));
  uVar3 = (uint)bVar1;
  uVar4 = FUN_0045f670((undefined4 *)&DAT_00492e14);
  MoveToXY((void *)(param_1 + 0x2c),uVar4,uVar3);
  FUN_0040c843(&DAT_004a1140 + *(int *)(param_1 + 0x24) * 0x19,*(HWND *)(param_1 + 4),
               *(void **)(param_1 + 0x24),*(byte *)(param_1 + 0x28));
  return;
}

