/* Ghidra pseudocode, not original source. Address: 00435d06 */

byte * __thiscall
FUN_00435d06(void *this,undefined4 param_1,uint param_2,byte *param_3,uint param_4,uint param_5,
            uint param_6)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  undefined3 extraout_var_09;
  undefined3 extraout_var_10;
  undefined1 *puVar4;
  undefined3 extraout_var_11;
  undefined3 extraout_var_12;
  undefined3 extraout_var_13;
  undefined3 extraout_var_14;
  byte *pbVar5;
  char local_1c;
  char local_18;
  uint local_14;
  byte *local_10;
  byte local_8 [4];
  
  FUN_0045f710(local_8);
  local_10 = param_3;
  pbVar5 = (byte *)(param_2 & 0xff);
  switch(pbVar5) {
  case (byte *)0x0:
    *param_3 = 0xff;
    break;
  case (byte *)0x1:
    for (local_14 = 0; local_14 < 4; local_14 = local_14 + 1) {
      puVar4 = FUN_004359f5((undefined1 *)&param_1,
                            CONCAT31((int3)((uint)pbVar5 >> 8),(undefined1)local_14));
      FUN_004065a0(local_8,puVar4);
      bVar1 = FUN_00435884(local_8);
      pbVar5 = (byte *)(uint)bVar1;
      if (pbVar5 != (byte *)0xff) {
        if ((param_4 & 0xff) == 0) {
          bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          bVar3 = FUN_00406710((int)this);
          if (CONCAT31(extraout_var,bVar2) == CONCAT31(extraout_var_00,bVar3)) goto LAB_00435ddb;
        }
        else {
LAB_00435ddb:
          if ((param_4 & 0xff) == 1) {
            bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
            bVar3 = FUN_00406710((int)this);
            if (CONCAT31(extraout_var_01,bVar2) == CONCAT31(extraout_var_02,bVar3))
            goto LAB_00435e1c;
          }
          pbVar5 = (byte *)(param_4 & 0xff);
          if (pbVar5 != (byte *)0x2) goto LAB_00435d5a;
        }
LAB_00435e1c:
        *local_10 = bVar1;
        pbVar5 = local_10 + 1;
        local_10 = pbVar5;
      }
LAB_00435d5a:
    }
    *local_10 = 0xff;
    break;
  case (byte *)0x2:
    for (local_14 = 0; local_14 < 8; local_14 = local_14 + 1) {
      puVar4 = FUN_004359f5((undefined1 *)&param_1,
                            CONCAT31((int3)((uint)pbVar5 >> 8),(undefined1)local_14));
      FUN_004065a0(local_8,puVar4);
      bVar1 = FUN_00435884(local_8);
      pbVar5 = (byte *)(uint)bVar1;
      if (pbVar5 != (byte *)0xff) {
        if ((param_4 & 0xff) == 0) {
          bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          bVar3 = FUN_00406710((int)this);
          if (CONCAT31(extraout_var_03,bVar2) == CONCAT31(extraout_var_04,bVar3)) goto LAB_00435ec7;
        }
        else {
LAB_00435ec7:
          if ((param_4 & 0xff) == 1) {
            bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
            bVar3 = FUN_00406710((int)this);
            if (CONCAT31(extraout_var_05,bVar2) == CONCAT31(extraout_var_06,bVar3))
            goto LAB_00435f08;
          }
          pbVar5 = (byte *)(param_4 & 0xff);
          if (pbVar5 != (byte *)0x2) goto LAB_00435e46;
        }
LAB_00435f08:
        *local_10 = bVar1;
        pbVar5 = local_10 + 1;
        local_10 = pbVar5;
      }
LAB_00435e46:
    }
    *local_10 = 0xff;
    break;
  case (byte *)0x3:
    for (local_14 = 0; local_14 < 8; local_14 = local_14 + 1) {
      puVar4 = FUN_004359f5((undefined1 *)&param_1,
                            CONCAT31((int3)((uint)pbVar5 >> 8),(undefined1)local_14));
      FUN_004065a0(local_8,puVar4);
      bVar1 = FUN_00435884(local_8);
      pbVar5 = (byte *)(uint)bVar1;
      if (pbVar5 != (byte *)0xff) {
        if ((param_4 & 0xff) == 0) {
          bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          bVar3 = FUN_00406710((int)this);
          if (CONCAT31(extraout_var_07,bVar2) == CONCAT31(extraout_var_08,bVar3)) goto LAB_00435fb3;
        }
        else {
LAB_00435fb3:
          if ((param_4 & 0xff) == 1) {
            bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
            bVar3 = FUN_00406710((int)this);
            if (CONCAT31(extraout_var_09,bVar2) == CONCAT31(extraout_var_10,bVar3))
            goto LAB_00435ff4;
          }
          pbVar5 = (byte *)(param_4 & 0xff);
          if (pbVar5 != (byte *)0x2) goto LAB_00435f32;
        }
LAB_00435ff4:
        *local_10 = bVar1;
        pbVar5 = local_10 + 1;
        local_10 = pbVar5;
      }
LAB_00435f32:
    }
    puVar4 = FUN_00435bf2(this,(char)param_1 + '\x02',param_1._1_1_,local_10,(char)param_4);
    puVar4 = FUN_00435bf2(this,(char)param_1 + -2,param_1._1_1_,puVar4,(char)param_4);
    puVar4 = FUN_00435bf2(this,(char)param_1,param_1._1_1_ + '\x02',puVar4,(char)param_4);
    puVar4 = FUN_00435bf2(this,(char)param_1,param_1._1_1_ + -2,puVar4,(char)param_4);
    *puVar4 = 0xff;
    break;
  case (byte *)0x4:
    if ((param_5 & 0xff) == 0xff) {
      param_5 = CONCAT31(param_5._1_3_,*(undefined1 *)((int)this + 6));
    }
    if ((param_6 & 0xff) == 0xff) {
      param_6 = CONCAT31(param_6._1_3_,*(undefined1 *)((int)this + 7));
    }
    if ((CONCAT11(param_1._1_1_,(char)param_1) & 0xff) == (param_5 & 0xff)) {
      local_18 = '\0';
    }
    else if ((param_5 & 0xff) < (CONCAT11(param_1._1_1_,(char)param_1) & 0xff)) {
      local_18 = '\x01';
    }
    else {
      local_18 = -1;
    }
    if ((CONCAT21(param_1._2_2_,param_1._1_1_) & 0xff) == (param_6 & 0xff)) {
      local_1c = '\0';
    }
    else if ((param_6 & 0xff) < (CONCAT21(param_1._2_2_,param_1._1_1_) & 0xff)) {
      local_1c = '\x01';
    }
    else {
      local_1c = -1;
    }
    puVar4 = FUN_00435bf2(this,(char)param_1 + local_18,param_1._1_1_ + local_1c,param_3,
                          (char)param_4);
    *puVar4 = 0xff;
    break;
  case (byte *)0x5:
    if ((param_5 & 0xff) == 0xff) {
      param_5 = CONCAT31(param_5._1_3_,*(undefined1 *)((int)this + 6));
    }
    if ((param_6 & 0xff) == 0xff) {
      param_6 = CONCAT31(param_6._1_3_,*(undefined1 *)((int)this + 7));
    }
    if ((CONCAT11(param_1._1_1_,(char)param_1) & 0xff) == (param_5 & 0xff)) {
      local_18 = '\0';
    }
    else if ((param_5 & 0xff) < (CONCAT11(param_1._1_1_,(char)param_1) & 0xff)) {
      local_18 = '\x01';
    }
    else {
      local_18 = -1;
    }
    if ((CONCAT21(param_1._2_2_,param_1._1_1_) & 0xff) == (param_6 & 0xff)) {
      local_1c = '\0';
    }
    else if ((param_6 & 0xff) < (CONCAT21(param_1._2_2_,param_1._1_1_) & 0xff)) {
      local_1c = '\x01';
    }
    else {
      local_1c = -1;
    }
    for (local_14 = 0; local_14 < 5; local_14 = local_14 + 1) {
      local_10 = FUN_00435bf2(this,(char)param_1 + local_18,param_1._1_1_ + local_1c,local_10,
                              (char)param_4);
      param_1._0_1_ = (char)param_1 + local_18;
      param_1._1_1_ = param_1._1_1_ + local_1c;
    }
    *local_10 = 0xff;
    break;
  case (byte *)0x6:
    pbVar5 = param_3;
    for (local_14 = 0; local_14 < 8; local_14 = local_14 + 1) {
      puVar4 = FUN_004359f5((undefined1 *)&param_1,
                            CONCAT31((int3)((uint)pbVar5 >> 8),(undefined1)local_14));
      FUN_004065a0(local_8,puVar4);
      bVar1 = FUN_00435884(local_8);
      pbVar5 = (byte *)(uint)bVar1;
      if (pbVar5 != (byte *)0xff) {
        if ((param_4 & 0xff) == 0) {
          bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          bVar3 = FUN_00406710((int)this);
          if (CONCAT31(extraout_var_11,bVar2) == CONCAT31(extraout_var_12,bVar3)) goto LAB_00436325;
        }
        else {
LAB_00436325:
          if ((param_4 & 0xff) == 1) {
            bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
            bVar3 = FUN_00406710((int)this);
            if (CONCAT31(extraout_var_13,bVar2) == CONCAT31(extraout_var_14,bVar3))
            goto LAB_00436365;
          }
          pbVar5 = (byte *)(param_4 & 0xff);
          if (pbVar5 != (byte *)0x2) goto LAB_004362a5;
        }
LAB_00436365:
        *local_10 = bVar1;
        pbVar5 = local_10 + 1;
        local_10 = pbVar5;
      }
LAB_004362a5:
    }
    for (local_14 = 0; local_14 < 3; local_14 = local_14 + 1) {
      puVar4 = FUN_00435bf2(this,(char)param_1 + -1 + (char)local_14,param_1._1_1_ + -2,local_10,
                            (char)param_4);
      local_10 = FUN_00435bf2(this,(char)param_1 + -1 + (char)local_14,param_1._1_1_ + '\x02',puVar4
                              ,(char)param_4);
    }
    for (local_14 = 0; local_14 < 3; local_14 = local_14 + 1) {
      puVar4 = FUN_00435bf2(this,(char)param_1 + -2,param_1._1_1_ + -1 + (char)local_14,local_10,
                            (char)param_4);
      local_10 = FUN_00435bf2(this,(char)param_1 + '\x02',param_1._1_1_ + -1 + (char)local_14,puVar4
                              ,(char)param_4);
    }
    puVar4 = FUN_00435bf2(this,(char)param_1 + '\x03',param_1._1_1_,local_10,(char)param_4);
    puVar4 = FUN_00435bf2(this,(char)param_1 + -3,param_1._1_1_,puVar4,(char)param_4);
    puVar4 = FUN_00435bf2(this,(char)param_1,param_1._1_1_ + '\x03',puVar4,(char)param_4);
    puVar4 = FUN_00435bf2(this,(char)param_1,param_1._1_1_ + -3,puVar4,(char)param_4);
    *puVar4 = 0xff;
  }
  return param_3;
}

