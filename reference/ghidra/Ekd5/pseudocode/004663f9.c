/* Ghidra pseudocode, not original source. Address: 004663f9 */

undefined4 __thiscall FUN_004663f9(void *this,HDC param_1,HWND param_2)

{
  HWND pHVar1;
  tagRECT local_14;
  
  pHVar1 = GetDlgItem(*(HWND *)((int)this + 0xc),0x564);
  if (param_2 == pHVar1) {
    GetClientRect(param_2,&local_14);
    FUN_0046146f((void *)((int)this + 0x54),param_1,&local_14,(char *)0x0,9);
  }
  return 0;
}

