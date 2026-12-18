/* Ghidra pseudocode, not original source. Address: 00463e67 */

void __fastcall FUN_00463e67(int param_1)

{
  HWND pHVar1;
  
  *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 1;
  pHVar1 = GetCapture();
  if (pHVar1 == *(HWND *)(param_1 + 0x10)) {
    ReleaseCapture();
  }
  return;
}

