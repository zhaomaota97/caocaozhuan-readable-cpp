/* Ghidra pseudocode, not original source. Address: 00419fe2 */

void __fastcall FUN_00419fe2(int param_1)

{
  undefined4 local_8;
  
  for (local_8 = 0; local_8 < 4; local_8 = local_8 + 1) {
    EndDialog(*(HWND *)(param_1 + local_8 * 4),0);
    *(undefined4 *)(param_1 + local_8 * 4) = 0;
  }
  return;
}

