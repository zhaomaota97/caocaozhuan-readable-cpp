/* Ghidra pseudocode, not original source. Address: 0040e501 */

int __thiscall FUN_0040e501(void *this,int *param_1,uint param_2)

{
  int iVar1;
  
  if (param_2 < 10) {
    *(char *)*param_1 = (char)param_2 + '0';
    *param_1 = *param_1 + 1;
    iVar1 = 1;
  }
  else {
    iVar1 = FUN_0040e501((void *)0xa,param_1,param_2 / 10);
    FUN_0040e501((void *)0xa,param_1,param_2 % 10);
    iVar1 = iVar1 + 1;
  }
  return iVar1;
}

