/* Ghidra pseudocode, not original source. Address: 00464060 */

bool __thiscall FUN_00464060(void *this,undefined4 param_1)

{
  WPARAM wParam;
  undefined4 local_1c [2];
  undefined4 local_14;
  
  local_1c[0] = 1;
  local_14 = param_1;
  wParam = SendMessageA(*(HWND *)((int)this + 0x10),0x100d,0xffffffff,(LPARAM)local_1c);
  if (wParam != 0xffffffff) {
    SendMessageA(*(HWND *)((int)this + 0x10),0x1015,wParam,wParam);
    UpdateWindow(*(HWND *)((int)this + 0x10));
  }
  return wParam != 0xffffffff;
}

