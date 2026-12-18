/* Ghidra pseudocode, not original source. Address: 0046e81f */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __thiscall FUN_0046e81f(void *this,uint param_1,undefined4 param_2,uint param_3)

{
  HCURSOR hCursor;
  HWND pHVar1;
  tagPOINT local_c;
  
  if (param_1 < 0x201) {
    if (param_1 == 0x200) {
      pHVar1 = GetCapture();
      if (pHVar1 == *(HWND *)((int)this + 4)) {
        local_c.x = (LONG)(short)param_3;
        local_c.y = (LONG)(short)(param_3 >> 0x10);
        ClientToScreen(*(HWND *)((int)this + 4),&local_c);
        SetWindowPos(*(HWND *)((int)this + 4),(HWND)0x0,local_c.x - _DAT_004b68f0,
                     local_c.y - _DAT_004b68f4,0,0,5);
      }
    }
    else if ((param_1 == 0x20) && (param_3 >> 0x10 == 0x205)) {
      SendMessageA(*(HWND *)((int)this + 4),0x111,2,0);
    }
  }
  else if (param_1 == 0x201) {
    SetCapture(*(HWND *)((int)this + 4));
    hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f86);
    DAT_004b68c0 = SetCursor(hCursor);
    _DAT_004b68f0 = param_3 & 0xffff;
    _DAT_004b68f4 = param_3 >> 0x10;
  }
  else if ((param_1 == 0x202) && (pHVar1 = GetCapture(), pHVar1 == *(HWND *)((int)this + 4))) {
    SetCursor(DAT_004b68c0);
    ReleaseCapture();
  }
  return 0;
}

