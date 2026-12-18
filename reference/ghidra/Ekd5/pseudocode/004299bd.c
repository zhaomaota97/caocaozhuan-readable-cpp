/* Ghidra pseudocode, not original source. Address: 004299bd */

void FUN_004299bd(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  undefined *this;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined4 extraout_ECX;
  undefined *local_c;
  
  FUN_00426aa8(0x80);
  iVar4 = FUN_0042c88d();
  if (iVar4 != 0) {
    uVar1 = extraout_var;
    if (DAT_004af4bc != DAT_004abf98) {
      DAT_004abf98 = DAT_004af4bc;
      uVar5 = FUN_00429b81();
      uVar1 = extraout_var_00;
      if ((uVar5 & 0xffff) == 1) {
        FUN_00426ba3();
        uVar1 = extraout_var_01;
      }
    }
    if ((DAT_0049cee0 == 0) && (DAT_00498078 < 0x80)) {
      this = FUN_00426aa8(CONCAT22(uVar1,DAT_00498078));
      if (DAT_0049cee4 == 0xffff) {
        local_c = FUN_00426aa8(0);
      }
      else {
        local_c = (undefined *)FUN_00426abd(extraout_ECX,(uint)DAT_0049cee4);
      }
      uVar1 = FUN_00429af7((int)this,(int)local_c);
      uVar2 = FUN_0042af70((int)this);
      FUN_0042af50(this,uVar1);
      FUN_004281b3();
      uVar3 = FUN_0042ac90((int)this);
      FUN_004268bc(uVar3);
      FUN_00460b9e(0x4b6028);
      FUN_00429733(1);
      FUN_0042af50(this,uVar2);
      FUN_004281b3();
      FUN_00426ba3();
      DAT_0049cee0 = -1;
    }
  }
  return;
}

