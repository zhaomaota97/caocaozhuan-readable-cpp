/* Ghidra pseudocode, not original source. Address: 10004673 */


undefined4 __cdecl FUN_10004673(int *param_1,char param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  if ((((param_2 != '\0') && (piVar1 = (int *)*param_1, *piVar1 == -0x1f928c9d)) && (piVar1[4] == 3)
      ) && (((piVar1[5] == 0x19930520 || (piVar1[5] == 0x19930521)) || (piVar1[5] == 0x19930522))))
  {
    iVar2 = ___vcrt_getptd();
    *(int **)(iVar2 + 0x10) = piVar1;
    iVar2 = param_1[1];
    iVar3 = ___vcrt_getptd();
    *(int *)(iVar3 + 0x14) = iVar2;
                    /* WARNING: Subroutine does not return */
    FUN_10009c65();
  }
  return 0;
}

