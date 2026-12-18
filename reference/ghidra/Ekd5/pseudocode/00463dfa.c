/* Ghidra pseudocode, not original source. Address: 00463dfa */

bool __thiscall FUN_00463dfa(void *this,undefined4 param_1)

{
  WPARAM wParam;
  
  wParam = FUN_00463fda(this,param_1);
  if (wParam != 0xffffffff) {
    FUN_00463f36((int)this);
    SendMessageA(*(HWND *)((int)this + 0x10),0x1008,wParam,0);
    SendMessageA(*(HWND *)((int)this + 0x10),0x102a,wParam,0);
    FUN_00463f67((int)this);
  }
  return wParam != 0xffffffff;
}

