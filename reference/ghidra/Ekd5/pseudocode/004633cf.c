/* Ghidra pseudocode, not original source. Address: 004633cf */

void __thiscall FUN_004633cf(void *this,undefined4 param_1)

{
  BOOL BVar1;
  
  *(undefined4 *)((int)this + 0x10) = param_1;
  if (*(int *)((int)this + 0xc) != 0) {
    BVar1 = IsWindowVisible(*(HWND *)((int)this + 8));
    if (BVar1 != 0) {
      InvalidateRect(*(HWND *)((int)this + 8),(RECT *)0x0,1);
      UpdateWindow(*(HWND *)((int)this + 8));
    }
  }
  return;
}

