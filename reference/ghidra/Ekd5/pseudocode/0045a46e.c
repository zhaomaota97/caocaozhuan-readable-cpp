/* Ghidra pseudocode, not original source. Address: 0045a46e */

undefined4 FUN_0045a46e(int param_1,byte param_2)

{
  int *piVar1;
  byte bVar2;
  char cVar3;
  bool bVar4;
  undefined1 uVar5;
  int *this;
  undefined4 uVar6;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  int *local_8;
  int iVar7;
  
  this = (int *)FUN_00456079(param_1);
  local_8 = (int *)0x0;
  bVar2 = FUN_00418d80((int)(&DAT_004a1b68 + param_1 * 0x48));
  if (bVar2 == param_2) {
    uVar6 = 1;
  }
  else if (this == (int *)0xffffffff) {
    uVar6 = 0xffffffff;
  }
  else {
    cVar3 = FUN_00418c90((int)this);
    if (cVar3 == '\x03') {
      FUN_0040dfb0(&DAT_004a1b68 + param_1 * 0x48,param_2);
      uVar6 = 1;
    }
    else {
      bVar4 = FUN_00406710((int)this);
      iVar7 = CONCAT31(extraout_var,bVar4);
      if ((iVar7 == 0) || (piVar1 = this, param_2 != 0)) {
        for (bVar2 = -(iVar7 != 0) & 0x23; piVar1 = local_8,
            bVar2 < (byte)((-(iVar7 != 0) & 0x50U) + 0x23); bVar2 = bVar2 + 1) {
          cVar3 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
          if (cVar3 == '\0') {
            piVar1 = (int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24);
            break;
          }
        }
      }
      local_8 = piVar1;
      if (local_8 == (int *)0x0) {
        FUN_00441744(this,0,0);
        FUN_0040dfb0(&DAT_004a1b68 + param_1 * 0x48,param_2);
        uVar6 = 0xffffffff;
      }
      else {
        FUN_0040dfb0(&DAT_004a1b68 + param_1 * 0x48,param_2);
        cVar3 = FUN_00418c90((int)this);
        if (cVar3 == '\x02') {
          FUN_00442ae4((int)this);
        }
        if (local_8 != this) {
          FUN_0045b700(local_8,this);
          uVar5 = FUN_0041c2b0((int)this);
          FUN_00442613(this,uVar5);
          FUN_00443120(this,0);
        }
        bVar4 = FUN_00406710((int)local_8);
        if (CONCAT31(extraout_var_00,bVar4) == 0) {
          cVar3 = FUN_0043f935((int *)&DAT_004b313c);
          if (CONCAT31(extraout_var_01,cVar3) == (uint)param_2) {
            FUN_0043fbd0(local_8,2);
          }
          else {
            FUN_0043fbd0(local_8,3);
          }
        }
        else if (param_2 == 0) {
          FUN_0043fbd0(local_8,0);
        }
        else {
          FUN_0043fbd0(local_8,1);
        }
        FUN_0043fe2c(local_8);
        cVar3 = FUN_00418c90((int)local_8);
        if (cVar3 == '\x02') {
          FUN_00442abb((int)local_8);
          if (param_2 == 0) {
            FUN_00442669(local_8,7);
          }
          FUN_0044a88a(0x4b3d08);
        }
        uVar6 = 1;
      }
    }
  }
  return uVar6;
}

