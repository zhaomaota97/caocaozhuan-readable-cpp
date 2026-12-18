/* Ghidra pseudocode, not original source. Address: 00426066 */

void __fastcall FUN_00426066(int param_1)

{
  if (*(int *)(param_1 + 8) == 0) {
    ShowCursor(1);
    *(undefined4 *)(param_1 + 8) = 1;
  }
  return;
}

