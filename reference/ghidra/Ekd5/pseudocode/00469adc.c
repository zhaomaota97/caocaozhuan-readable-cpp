/* Ghidra pseudocode, not original source. Address: 00469adc */

void __thiscall FUN_00469adc(void *this,int param_1)

{
  HWND hWnd;
  WPARAM WVar1;
  LRESULT LVar2;
  undefined4 local_8;
  
  hWnd = GetDlgItem(*(HWND *)((int)this + 4),0x44a);
  WVar1 = SendMessageA(hWnd,0x147,0,0);
  local_8 = WVar1 + param_1;
  LVar2 = SendMessageA(hWnd,0x146,0,0);
  if ((int)local_8 < 0) {
    local_8 = 0;
  }
  else if (LVar2 <= (int)local_8) {
    local_8 = LVar2 - 1;
  }
  if (local_8 != WVar1) {
    SendMessageA(hWnd,0x14e,local_8,0);
    FUN_00469ecb(this,9,(HWND)0x0);
  }
  return;
}

