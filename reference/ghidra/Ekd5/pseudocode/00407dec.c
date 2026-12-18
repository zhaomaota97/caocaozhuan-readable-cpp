/* Ghidra pseudocode, not original source. Address: 00407dec */

void __thiscall FUN_00407dec(void *this,uint param_1,int param_2,byte param_3)

{
  byte bVar1;
  bool bVar2;
  undefined1 uVar3;
  ushort uVar4;
  uint uVar5;
  int iVar6;
  undefined2 extraout_var_01;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  byte local_19;
  byte local_18;
  
  if ((char)param_1 == '\0') {
    param_2 = param_2 + -2;
  }
  else if ((char)param_1 == '\x01') {
    param_2 = param_2 + 0x24;
  }
  else {
    if ((char)param_1 != '\x02') {
      return;
    }
    param_2 = param_2 + 0x33;
  }
  uVar5 = FUN_0040c6ea((uint)(&DAT_004a1140 + param_2 * 0x19));
  if ((uVar5 & 0xff) == (param_1 & 0xff)) {
    uVar5 = FUN_00407907(this,(byte)param_2);
    if (uVar5 != 0) {
      iVar6 = FUN_0040c76e((uint)(&DAT_004a1140 + param_2 * 0x19));
      bVar1 = (-(iVar6 != 0) & 6U) + 3;
      if (param_3 == 0) {
        iVar6 = FUN_0040c76e((uint)(&DAT_004a1140 + param_2 * 0x19));
        if (iVar6 == 0) {
          if (*(byte *)((int)this + 0x2c) < 0x24) {
            local_19 = (char)((uint)*(byte *)((int)this + 0x2c) % 0xc >> 2) + 1;
          }
          else {
            local_19 = 3;
          }
        }
        else if (((int)(uint)*(byte *)((int)this + 0x2c) >> 2) + 1U < 10) {
          local_19 = (char)((int)(uint)*(byte *)((int)this + 0x2c) >> 2) + 1;
        }
        else {
          local_18 = 9;
          local_19 = local_18;
        }
      }
      else {
        local_19 = param_3;
        if ((param_3 != 0xff) && (local_19 = param_3, bVar1 < param_3)) {
          local_19 = bVar1;
        }
      }
      bVar2 = local_19 < bVar1;
      if ((param_1 & 0xff) == 2) {
        local_19 = 0xff;
      }
      FUN_00407d78(this,param_1 & 0xff,(byte)param_2,local_19,bVar2 + -1);
      uVar4 = FUN_00409500(this);
      bVar2 = FUN_0041a190(CONCAT22(extraout_var_01,uVar4));
      if ((CONCAT31(extraout_var,bVar2) != 0) &&
         (uVar3 = FUN_00409600((int)(&DAT_004a1140 + param_2 * 0x19)),
         CONCAT31(extraout_var_00,uVar3) != 0)) {
        FUN_0041a1b0(param_2 + 3,1);
      }
    }
  }
  return;
}

