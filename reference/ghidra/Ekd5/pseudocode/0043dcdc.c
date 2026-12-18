/* Ghidra pseudocode, not original source. Address: 0043dcdc */

void __fastcall FUN_0043dcdc(void *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  uint uVar2;
  
  while( true ) {
    bVar1 = FUN_00425af0(param_1,2);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      return;
    }
    uVar2 = FUN_0043dd2b(param_1);
    if ((uVar2 & 0xff) == 0xff) break;
    FUN_0043dda8(param_1,(byte)uVar2);
  }
  return;
}

