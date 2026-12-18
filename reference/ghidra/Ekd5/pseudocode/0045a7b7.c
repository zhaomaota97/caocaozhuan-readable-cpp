/* Ghidra pseudocode, not original source. Address: 0045a7b7 */

undefined4 FUN_0045a7b7(int param_1,int param_2,int param_3)

{
  undefined *this;
  undefined4 uVar1;
  
  this = FUN_00456079(param_1);
  if (this == (undefined *)0xffffffff) {
    uVar1 = 0xffffffff;
  }
  else {
    FUN_00442718(this,0x80);
    FUN_00441744(this,param_2,param_3);
    FUN_00406690(this,0x80);
    uVar1 = 1;
  }
  return uVar1;
}

