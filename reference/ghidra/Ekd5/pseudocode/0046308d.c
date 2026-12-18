/* Ghidra pseudocode, not original source. Address: 0046308d */

void __fastcall FUN_0046308d(int param_1)

{
  BOOL BVar1;
  HDC hDC;
  
  BVar1 = IsWindow(*(HWND *)(param_1 + 8));
  if ((BVar1 != 0) && (*(int *)(param_1 + 0xc) == 0)) {
    hDC = GetDC(*(HWND *)(param_1 + 8));
    FUN_00409b08((void *)(param_1 + 0x10),hDC);
    ReleaseDC(*(HWND *)(param_1 + 8),hDC);
    InvalidateRect(*(HWND *)(param_1 + 8),(RECT *)0x0,0);
    UpdateWindow(*(HWND *)(param_1 + 8));
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  return;
}

