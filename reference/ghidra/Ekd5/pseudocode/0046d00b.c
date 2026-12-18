/* Ghidra pseudocode, not original source. Address: 0046d00b */

undefined4 FUN_0046d00b(undefined4 param_1,int param_2,uint param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  
  if (param_2 == 0x110) {
    DAT_004b68e4 = param_4;
    FUN_00472a30(param_4,param_1);
  }
  else if (param_2 == 2) {
    FUN_004680e7(DAT_004b68e4,param_1,2,param_3,param_4);
    FUN_00472a30(DAT_004b68e4,0);
    DAT_004b68e4 = (undefined4 *)0x0;
    return 0;
  }
  if (DAT_004b68e4 == (undefined4 *)0x0) {
    uVar1 = 0;
  }
  else {
    uVar1 = FUN_004680e7(DAT_004b68e4,param_1,param_2,param_3,param_4);
  }
  return uVar1;
}

