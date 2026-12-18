/* Ghidra pseudocode, not original source. Address: 00459d8b */

undefined4 FUN_00459d8b(int param_1,byte param_2,int param_3,byte param_4,byte param_5)

{
  bool bVar1;
  undefined *this;
  undefined4 uVar2;
  undefined3 extraout_var;
  
  this = FUN_00456079(param_1);
  if (this == (undefined *)0xffffffff) {
    uVar2 = 0xffffffff;
  }
  else if (param_2 < 7) {
    bVar1 = FUN_0041a190(param_1);
    if (CONCAT31(extraout_var,bVar1) == 0) {
      FUN_00406690(this,0x80);
      FUN_00442669(this,(&DAT_0048e380)[(uint)param_2 * 4]);
      switch(param_2) {
      case 0:
        break;
      case 3:
      case 5:
        FUN_0045a751(param_1,param_3);
        break;
      case 4:
      case 6:
        FUN_0045a6bf(param_1,param_4,param_5);
      }
      uVar2 = 1;
    }
    else {
      uVar2 = 0xffffffff;
    }
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}

