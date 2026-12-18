/* Ghidra pseudocode, not original source. Address: 00465225 */

undefined4 __fastcall FUN_00465225(int *param_1)

{
  HWND pHVar1;
  LRESULT LVar2;
  undefined4 uVar3;
  undefined1 local_30 [12];
  undefined4 local_24;
  undefined4 local_20;
  WPARAM local_8;
  
  pHVar1 = GetCapture();
  if (pHVar1 == (HWND)param_1[4]) {
    local_8 = (**(code **)(*param_1 + 0x10))();
    if ((int)local_8 < 0) {
      ReleaseCapture();
      (**(code **)(*param_1 + 0x40))();
      uVar3 = 0;
    }
    else {
      LVar2 = SendMessageA((HWND)param_1[4],0x102c,local_8,2);
      if (LVar2 != 2) {
        local_20 = 3;
        local_24 = 3;
        SendMessageA((HWND)param_1[4],0x102b,local_8,(LPARAM)local_30);
      }
      uVar3 = 1;
    }
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

