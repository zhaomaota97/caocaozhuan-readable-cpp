/* Ghidra pseudocode, not original source. Address: 0046a852 */

undefined4 __fastcall FUN_0046a852(int *param_1)

{
  byte bVar1;
  HWND pHVar2;
  
  pHVar2 = GetCapture();
  if (pHVar2 == (HWND)param_1[1]) {
    bVar1 = FUN_00469b7e((int)param_1);
    (**(code **)(*param_1 + 4))(bVar1);
    if (2 < bVar1) {
      ReleaseCapture();
    }
  }
  return 0;
}

