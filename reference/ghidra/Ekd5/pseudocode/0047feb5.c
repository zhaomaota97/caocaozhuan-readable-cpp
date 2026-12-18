/* Ghidra pseudocode, not original source. Address: 0047feb5 */

int __cdecl FUN_0047feb5(undefined *param_1,int param_2,undefined1 param_3)

{
  int iVar1;
  
  iVar1 = param_2;
  if (0 < param_2) {
    do {
      (*(code *)param_1)(param_3);
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return param_2;
}

