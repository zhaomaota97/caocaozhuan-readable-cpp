/* Ghidra pseudocode, not original source. Address: 00462af9 */

void __fastcall FUN_00462af9(int param_1)

{
  ShowWindow(*(HWND *)(param_1 + 0xc),0);
  SetParent(*(HWND *)(param_1 + 0xc),(HWND)0x0);
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

