/* Ghidra pseudocode, not original source. Address: 00460b9e */

void __fastcall FUN_00460b9e(int param_1)

{
  if (*(int *)(param_1 + 8) == 0) {
    ShowWindow(DAT_004b5ff0,0);
    *(undefined4 *)(param_1 + 8) = 1;
  }
  return;
}

