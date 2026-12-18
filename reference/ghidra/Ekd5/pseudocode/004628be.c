/* Ghidra pseudocode, not original source. Address: 004628be */

void __fastcall FUN_004628be(int param_1)

{
  if (*(int *)(param_1 + 4) != 0) {
    FUN_00462696(DAT_004b68cc,*(int *)(param_1 + 8));
    SetWindowLongA(*(HWND *)(param_1 + 8),-4,*(LONG *)(param_1 + 4));
    *(undefined4 *)(param_1 + 4) = 0;
  }
  return;
}

