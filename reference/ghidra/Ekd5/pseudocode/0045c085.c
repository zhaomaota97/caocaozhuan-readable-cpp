/* Ghidra pseudocode, not original source. Address: 0045c085 */

void __thiscall FUN_0045c085(void *this,undefined1 param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  HWND pHVar2;
  BOOL BVar3;
  
  *(undefined1 *)((int)this + 9) = param_1;
  if ((*(char *)((int)this + 9) != -1) &&
     (bVar1 = FUN_0045c0ee((int)this), CONCAT31(extraout_var,bVar1) != 0)) {
    BVar3 = 1;
    pHVar2 = GetDlgItem(*(HWND *)((int)this + 0x88),1);
    EnableWindow(pHVar2,BVar3);
    return;
  }
  BVar3 = 0;
  pHVar2 = GetDlgItem(*(HWND *)((int)this + 0x88),1);
  EnableWindow(pHVar2,BVar3);
  return;
}

