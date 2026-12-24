/* Ghidra pseudocode, not original source. Address: 10008686 */


bool __thiscall FUN_10008686(void *this,int *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)this;
  if (iVar1 == 0) {
    *(undefined1 *)(param_1 + 7) = 1;
    param_1[6] = 0x16;
    FUN_1000a760((wchar_t *)0x0,(wchar_t *)0x0,(wchar_t *)0x0,0,0,param_1);
  }
  return iVar1 != 0;
}

