/* Ghidra pseudocode, not original source. Address: 0047257e */

void __cdecl FUN_0047257e(HWND param_1)

{
  InvalidateRect(param_1,(RECT *)0x0,1);
  UpdateWindow(param_1);
  if (param_1 == DAT_004b6a68) {
    InvalidateRect(DAT_004b6014,(RECT *)0x0,1);
    UpdateWindow(DAT_004b6014);
    InvalidateRect(DAT_004b6018,(RECT *)0x0,1);
    UpdateWindow(DAT_004b6018);
    InvalidateRect(DAT_004b5fdc,(RECT *)0x0,1);
    UpdateWindow(DAT_004b5fdc);
  }
  return;
}

