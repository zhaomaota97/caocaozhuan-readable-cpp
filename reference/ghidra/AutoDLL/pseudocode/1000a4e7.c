/* Ghidra pseudocode, not original source. Address: 1000a4e7 */


void __cdecl FUN_1000a4e7(int param_1,int *param_2,int param_3)

{
  int iVar1;
  
  if ((*param_2 != (&DAT_1001f7dc)[param_3]) && ((*(uint *)(param_1 + 0x350) & DAT_1001e778) == 0))
  {
    iVar1 = FUN_1000d019();
    *param_2 = iVar1;
  }
  return;
}

