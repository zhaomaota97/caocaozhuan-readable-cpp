/* Ghidra pseudocode, not original source. Address: 0046d1d5 */

undefined4 __cdecl FUN_0046d1d5(int param_1)

{
  int iVar1;
  undefined4 local_8;
  
  if ((DAT_004b68e8 != (void *)0x0) &&
     (iVar1 = FUN_00462650(DAT_004b68e8,param_1,&local_8), iVar1 != 0)) {
    return local_8;
  }
  return 0;
}

