/* Ghidra pseudocode, not original source. Address: 10004716 */


undefined4 __cdecl FUN_10004716(undefined4 *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  piVar1 = (int *)*param_1;
  if ((*piVar1 == -0x1fbcbcae) || (*piVar1 == -0x1fbcb0b3)) {
    iVar3 = ___vcrt_getptd();
    if (0 < *(int *)(iVar3 + 0x18)) {
      iVar3 = ___vcrt_getptd();
      *(int *)(iVar3 + 0x18) = *(int *)(iVar3 + 0x18) + -1;
    }
  }
  else if (*piVar1 == -0x1f928c9d) {
    iVar3 = ___vcrt_getptd();
    *(int **)(iVar3 + 0x10) = piVar1;
    uVar2 = param_1[1];
    iVar3 = ___vcrt_getptd();
    *(undefined4 *)(iVar3 + 0x14) = uVar2;
                    /* WARNING: Subroutine does not return */
    FUN_10009c65();
  }
  return 0;
}

