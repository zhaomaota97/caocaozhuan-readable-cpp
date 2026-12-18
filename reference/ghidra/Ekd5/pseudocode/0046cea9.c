/* Ghidra pseudocode, not original source. Address: 0046cea9 */

undefined4 FUN_0046cea9(undefined4 param_1,int param_2,uint param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  
  if (param_2 == 0x110) {
    DAT_004b68dc = param_4;
    FUN_0045f650(param_4,param_1);
  }
  else if (param_2 == 2) {
    FUN_0046b7ce(DAT_004b68dc,param_1,2,param_3,param_4);
    FUN_0045f650(DAT_004b68dc,0);
    DAT_004b68dc = (undefined4 *)0x0;
    return 0;
  }
  if (DAT_004b68dc == (undefined4 *)0x0) {
    uVar1 = 0;
  }
  else {
    uVar1 = FUN_0046b7ce(DAT_004b68dc,param_1,param_2,param_3,param_4);
  }
  return uVar1;
}

