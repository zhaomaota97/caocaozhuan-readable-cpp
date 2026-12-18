/* Ghidra pseudocode, not original source. Address: 0045d42e */

void __thiscall FUN_0045d42e(void *this,HDC param_1,HWND param_2)

{
  int iVar1;
  tagRECT local_14;
  
  GetClientRect(param_2,&local_14);
  iVar1 = GetDlgCtrlID(param_2);
  switch(iVar1) {
  case 0x560:
    FUN_0046146f((void *)((int)this + 0x114),param_1,&local_14,&DAT_004b5f5c,1);
    break;
  case 0x564:
    FUN_0046146f((void *)((int)this + 0x134),param_1,&local_14,&DAT_004b5f60,3);
    break;
  case 0x565:
    FUN_0046146f((void *)((int)this + 0x154),param_1,&local_14,&DAT_004b5f64,5);
    break;
  case 0x566:
    FUN_0046146f((void *)((int)this + 0x174),param_1,&local_14,&DAT_004b5f68,6);
    break;
  case 0x567:
    FUN_0046146f((void *)((int)this + 0x194),param_1,&local_14,&DAT_004b5f6c,6);
    break;
  case 0x568:
    FUN_0046146f((void *)((int)this + 0x1b4),param_1,&local_14,&DAT_004b5f70,6);
    break;
  case 0x569:
    FUN_0046146f((void *)((int)this + 0x1d4),param_1,&local_14,&DAT_004b5f74,6);
    break;
  case 0x56a:
    FUN_0046146f((void *)((int)this + 500),param_1,&local_14,&DAT_004b5f78,6);
  }
  return;
}

