/* Ghidra pseudocode, not original source. Address: 0046e70c */

void __thiscall FUN_0046e70c(void *this,HWND param_1)

{
  BOOL BVar1;
  
  BVar1 = IsWindowEnabled(param_1);
  if (BVar1 == 0) {
    EnableWindow(param_1,1);
    *(undefined4 *)((int)this + 0x14) = 1;
  }
  FUN_0046280a(this,param_1);
  return;
}

