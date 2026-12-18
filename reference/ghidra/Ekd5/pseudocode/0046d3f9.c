/* Ghidra pseudocode, not original source. Address: 0046d3f9 */

void __fastcall FUN_0046d3f9(int param_1)

{
  HWND hWnd;
  
  *(undefined4 *)(param_1 + 0x28) = 0;
  hWnd = GetParent(*(HWND *)(param_1 + 4));
  SetActiveWindow(hWnd);
  DestroyWindow(*(HWND *)(param_1 + 4));
  return;
}

