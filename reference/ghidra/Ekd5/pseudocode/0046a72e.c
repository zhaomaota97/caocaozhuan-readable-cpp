/* Ghidra pseudocode, not original source. Address: 0046a72e */

void __fastcall FUN_0046a72e(int param_1)

{
  HWND pHVar1;
  
  *(int *)(param_1 + 0x2c) = *(int *)(param_1 + 0x2c) + 1;
  pHVar1 = GetCapture();
  if (pHVar1 == *(HWND *)(param_1 + 4)) {
    ReleaseCapture();
  }
  return;
}

