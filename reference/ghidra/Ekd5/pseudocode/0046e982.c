/* Ghidra pseudocode, not original source. Address: 0046e982 */

void __fastcall FUN_0046e982(int param_1)

{
  HWND hWnd;
  HCURSOR hCursor;
  
  hWnd = GetParent(*(HWND *)(param_1 + 4));
  EnableWindow(hWnd,1);
  if (hWnd != (HWND)0x0) {
    FUN_0046e523((void *)(param_1 + 0xc),*(int *)(param_1 + 4),hWnd);
  }
  hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f00);
  SetCursor(hCursor);
  return;
}

