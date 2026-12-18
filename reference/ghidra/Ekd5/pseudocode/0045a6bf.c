/* Ghidra pseudocode, not original source. Address: 0045a6bf */

undefined4 FUN_0045a6bf(int param_1,byte param_2,byte param_3)

{
  undefined *this;
  undefined4 uVar1;
  
  this = FUN_00456079(param_1);
  if (this == (undefined *)0xffffffff) {
    uVar1 = 0xffffffff;
  }
  else if ((param_2 < DAT_004b422c) && (param_3 < DAT_004b422d)) {
    FUN_00406690(this,0x80);
    FUN_0044268c(this,param_2,param_3);
    uVar1 = 1;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

