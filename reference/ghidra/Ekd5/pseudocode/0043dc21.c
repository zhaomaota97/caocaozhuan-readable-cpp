/* Ghidra pseudocode, not original source. Address: 0043dc21 */

void __fastcall FUN_0043dc21(void *param_1)

{
  byte bVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_004066e0(param_1,4);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    while ((bVar2 = FUN_00425af0(param_1,2), CONCAT31(extraout_var_00,bVar2) == 0 &&
           (bVar1 = FUN_004664cb(param_1), bVar1 != 0xff))) {
      FUN_0043dc99(param_1,bVar1);
    }
  }
  else {
    FUN_0047467a(&DAT_004b69b0,2,1);
    FUN_0042f699(2);
  }
  return;
}

