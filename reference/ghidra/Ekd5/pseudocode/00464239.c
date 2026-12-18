/* Ghidra pseudocode, not original source. Address: 00464239 */

LRESULT __thiscall FUN_00464239(void *this,LPRECT param_1)

{
  LRESULT LVar1;
  HWND pHVar2;
  BOOL BVar3;
  LRESULT LVar4;
  LPRECT lpRect;
  LPRECT local_1c;
  WPARAM local_c;
  
  LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1004,0,0);
  local_c = 0;
  if (LVar1 == 0) {
    if (0 < *(int *)((int)this + 0x4c)) {
      pHVar2 = (HWND)FUN_0044f7b0((int)this + 0x40);
      BVar3 = IsWindow(pHVar2);
      if (BVar3 == 0) {
        lpRect = param_1;
        pHVar2 = (HWND)FUN_0044f7b0((int)this + 0x40);
        GetClientRect(pHVar2,lpRect);
        param_1->bottom = param_1->top;
      }
      else {
        GetClientRect(pHVar2,param_1);
        param_1->top = param_1->bottom;
      }
      param_1->bottom = param_1->bottom + *(int *)((int)this + 0x4c);
      return 1;
    }
    FUN_00463d83(this,0,0);
  }
  else {
    local_c = FUN_0046400e((int)this);
  }
  if (param_1 == (LPRECT)0x0) {
    local_1c = (LPRECT)0x0;
  }
  else {
    param_1->left = 0;
    local_1c = param_1;
  }
  LVar4 = SendMessageA(*(HWND *)((int)this + 0x10),0x100e,local_c,(LPARAM)local_1c);
  if (LVar4 != 0) {
    *(LONG *)((int)this + 0x4c) = param_1->bottom - param_1->top;
  }
  if (LVar1 == 0) {
    FUN_00463dfa(this,0);
  }
  return LVar4;
}

