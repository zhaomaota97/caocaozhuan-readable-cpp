/* Ghidra pseudocode, not original source. Address: 00402574 */

void FUN_00402574(DWORD *param_1)

{
  int iVar1;
  
  iVar1 = FUN_004026ba((int *)param_1);
  if (iVar1 == 0) {
    FUN_004025ae(param_1,0);
  }
  else {
    FUN_004036a0(param_1,2);
  }
                    /* WARNING: Subroutine does not return */
  ExitThread(*param_1);
}

