/* Ghidra pseudocode, not original source. Address: 004644a6 */

undefined4 __fastcall FUN_004644a6(void *param_1)

{
  POINT Point;
  HWND pHVar1;
  BOOL BVar2;
  LONG local_34;
  int local_30;
  undefined4 local_28;
  tagPOINT local_20;
  tagRECT local_14;
  
  GetCursorPos(&local_20);
  Point.y = local_20.y;
  Point.x = local_20.x;
  pHVar1 = WindowFromPoint(Point);
  if (pHVar1 == *(HWND *)((int)param_1 + 0x10)) {
    BVar2 = ScreenToClient(*(HWND *)((int)param_1 + 0x10),&local_20);
    if (BVar2 == 0) {
      local_28 = 0xffffffff;
    }
    else {
      FUN_00464239(param_1,&local_14);
      if (local_20.y < local_14.top) {
        local_28 = 0xffffffff;
      }
      else {
        local_34 = local_20.x;
        local_30 = local_20.y;
        SendMessageA(*(HWND *)((int)param_1 + 0x10),0x1012,0,(LPARAM)&local_34);
      }
    }
  }
  else {
    local_28 = 0xffffffff;
  }
  return local_28;
}

