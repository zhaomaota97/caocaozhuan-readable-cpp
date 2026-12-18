/* Ghidra pseudocode, not original source. Address: 004192c5 */

undefined4 __fastcall FUN_004192c5(int *param_1)

{
  BOOL BVar1;
  undefined4 uVar2;
  
  if (*param_1 == 0) {
    uVar2 = 1;
  }
  else {
    BVar1 = CloseHandle((HANDLE)*param_1);
    if (BVar1 == 0) {
      uVar2 = 0;
    }
    else {
      *param_1 = 0;
      uVar2 = 1;
    }
  }
  return uVar2;
}

