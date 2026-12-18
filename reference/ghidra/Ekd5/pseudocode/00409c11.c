/* Ghidra pseudocode, not original source. Address: 00409c11 */

int __fastcall FUN_00409c11(int *param_1)

{
  int iVar1;
  
  if (*param_1 == 0) {
    iVar1 = 0;
  }
  else if (*(int *)(*param_1 + 8) < 0) {
    iVar1 = -*(int *)(*param_1 + 8);
  }
  else {
    iVar1 = *(int *)(*param_1 + 8);
  }
  return iVar1;
}

