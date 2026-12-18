/* Ghidra pseudocode, not original source. Address: 00429159 */

undefined4 __cdecl FUN_00429159(short param_1,undefined2 param_2,undefined2 param_3,ushort param_4)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  undefined2 extraout_var;
  undefined4 uVar5;
  undefined *this;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  uint uVar6;
  undefined2 extraout_var_02;
  uint uVar7;
  undefined2 extraout_var_03;
  uint uVar8;
  uint uVar9;
  int iVar10;
  
  if (3 < param_4) {
    param_4 = 0;
  }
  uVar1 = FUN_0042896a(param_1);
  if (uVar1 < 0x80) {
    this = FUN_00426aa8(CONCAT22(extraout_var,uVar1));
    sVar2 = FUN_00418e70((int)this);
    if (sVar2 == 4) {
      iVar10 = 0;
      uVar9 = 1;
      uVar7 = CONCAT22(extraout_var_02,param_3);
      uVar8 = CONCAT22(extraout_var_03,param_2);
      sVar2 = FUN_0042ad10((int)this);
      sVar3 = FUN_0042acf0((int)this);
      uVar4 = FUN_0042add0((int)this);
      uVar6 = CONCAT22(extraout_var_00,uVar4);
      uVar4 = FUN_0042aa20((int)this);
      iVar10 = FUN_00429266(CONCAT22(extraout_var_01,uVar4),uVar6,sVar3,sVar2,uVar8,uVar7,uVar9,
                            iVar10);
      if (iVar10 == 1) {
        uVar6 = FUN_0042869c(this,param_4,0);
        if ((uVar6 & 0xffff) == 0xffff) {
          uVar5 = 0xffff;
        }
        else {
          FUN_0042af90(this,2);
          FUN_0042af30(this,0);
          FUN_0042a4b0(this,0);
          FUN_0040e180(this,0);
          uVar5 = 0;
        }
      }
      else {
        uVar5 = 0xffff;
      }
    }
    else {
      uVar5 = 0xffff;
    }
  }
  else {
    uVar5 = 0xffff;
  }
  return uVar5;
}

