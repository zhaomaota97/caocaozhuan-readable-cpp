/* Ghidra pseudocode, not original source. Address: 1000a489 */


void __cdecl FUN_1000a489(int param_1,int *param_2,int param_3)

{
  int iVar1;
  
  if ((*param_2 != (&DAT_1001f430)[param_3]) && ((*(uint *)(param_1 + 0x350) & DAT_1001e778) == 0))
  {
    iVar1 = FUN_1000e3ca();
    *param_2 = iVar1;
  }
  return;
}

