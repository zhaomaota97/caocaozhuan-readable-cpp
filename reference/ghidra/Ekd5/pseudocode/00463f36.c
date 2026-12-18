/* Ghidra pseudocode, not original source. Address: 00463f36 */

void __fastcall FUN_00463f36(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x24);
  *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + 1;
  if (iVar1 == 0) {
    LockWindowUpdate(*(HWND *)(param_1 + 0xc));
  }
  return;
}

