/* Ghidra pseudocode, not original source. Address: 004261dd */

int __thiscall FUN_004261dd(void *this,HWND param_1)

{
  HWND pHVar1;
  int iVar2;
  
  pHVar1 = GetActiveWindow();
  if (param_1 == pHVar1) {
    GetCursorPos((LPPOINT)((int)this + 0x10));
    *(undefined4 *)((int)this + 0x18) = *(undefined4 *)((int)this + 0x10);
    *(undefined4 *)((int)this + 0x1c) = *(undefined4 *)((int)this + 0x14);
    ScreenToClient(param_1,(LPPOINT)((int)this + 0x18));
    iVar2 = (int)this + 0x18;
  }
  else {
    iVar2 = (int)this + 0x20;
  }
  return iVar2;
}

