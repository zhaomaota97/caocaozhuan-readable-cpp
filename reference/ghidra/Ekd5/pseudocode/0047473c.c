/* Ghidra pseudocode, not original source. Address: 0047473c */

BOOL __fastcall FUN_0047473c(int *param_1)

{
  BOOL BVar1;
  
  if ((param_1[1] == 0) || (*param_1 == -1)) {
    BVar1 = 1;
  }
  else {
    param_1[1] = 0;
    BVar1 = FUN_004746ca(param_1,*param_1);
  }
  return BVar1;
}

