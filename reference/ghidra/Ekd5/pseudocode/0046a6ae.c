/* Ghidra pseudocode, not original source. Address: 0046a6ae */

void __thiscall FUN_0046a6ae(void *this,HDC param_1,HWND param_2)

{
  HWND pHVar1;
  BOOL BVar2;
  int local_18;
  tagRECT local_14;
  
  for (local_18 = 0; local_18 < 2; local_18 = local_18 + 1) {
    pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),*(int *)(&DAT_00486a70 + local_18 * 4));
    if (param_2 == pHVar1) {
      BVar2 = IsWindowEnabled(param_2);
      if (BVar2 != 0) {
        GetClientRect(param_2,&local_14);
        FUN_0046146f((void *)((int)this + local_18 * 0x20 + 0x30),param_1,&local_14,(char *)0x0,5);
      }
    }
  }
  return;
}

