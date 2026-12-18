/* Ghidra pseudocode, not original source. Address: 0045c528 */

void __thiscall FUN_0045c528(void *this,int param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  HWND hWnd;
  BOOL bEnable;
  
  if (param_1 != 0) {
    *(int *)((int)this + 0x88) = param_1;
  }
  if (*(int *)((int)this + 0x108) != 0) {
    bVar1 = FUN_0045c0ee((int)this);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      bEnable = 1;
      hWnd = GetDlgItem(*(HWND *)((int)this + 0x88),1);
      EnableWindow(hWnd,bEnable);
    }
  }
  return;
}

