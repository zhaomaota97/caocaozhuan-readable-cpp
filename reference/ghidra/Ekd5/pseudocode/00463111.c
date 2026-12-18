/* Ghidra pseudocode, not original source. Address: 00463111 */

void __fastcall FUN_00463111(int param_1)

{
  BOOL BVar1;
  
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
  if ((*(int *)(param_1 + 0xc) == 0) && (BVar1 = IsWindow(*(HWND *)(param_1 + 8)), BVar1 != 0)) {
    FUN_0040a51c((int *)(param_1 + 0x10));
    InvalidateRect(*(HWND *)(param_1 + 8),(RECT *)0x0,0);
    UpdateWindow(*(HWND *)(param_1 + 8));
    return;
  }
  if (*(int *)(param_1 + 0xc) < 0) {
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  return;
}

