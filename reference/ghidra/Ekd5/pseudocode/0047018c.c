/* Ghidra pseudocode, not original source. Address: 0047018c */

void __thiscall FUN_0047018c(void *this,HDC param_1,HWND param_2)

{
  HWND pHVar1;
  undefined1 local_34 [32];
  tagRECT local_14;
  
  FUN_0040e340(param_1,param_2);
  pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),0x565);
  if (param_2 == pHVar1) {
    FUN_004613f3(local_34,(uint)*(byte *)((int)this + 0x29),100,100,0x26);
    GetClientRect(param_2,&local_14);
    FUN_0046146f(local_34,param_1,&local_14,(char *)0x0,5);
  }
  return;
}

