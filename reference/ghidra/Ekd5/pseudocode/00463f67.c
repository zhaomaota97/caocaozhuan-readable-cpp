/* Ghidra pseudocode, not original source. Address: 00463f67 */

void __fastcall FUN_00463f67(int param_1)

{
  *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + -1;
  if (*(int *)(param_1 + 0x24) < 1) {
    *(undefined4 *)(param_1 + 0x24) = 0;
    LockWindowUpdate((HWND)0x0);
  }
  return;
}

