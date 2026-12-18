/* Ghidra pseudocode, not original source. Address: 0046e749 */

void __fastcall FUN_0046e749(int param_1)

{
  if (*(int *)(param_1 + 0x14) != 0) {
    EnableWindow(*(HWND *)(param_1 + 8),0);
    *(undefined4 *)(param_1 + 0x14) = 0;
  }
  FUN_004628be(param_1);
  return;
}

