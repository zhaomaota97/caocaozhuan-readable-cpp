/* Ghidra pseudocode, not original source. Address: 00456140 */

void FUN_00456140(byte param_1,byte param_2,char param_3,byte param_4,int param_5,int param_6)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  char local_13c;
  char local_134;
  undefined4 *local_130;
  int local_12c [65];
  char local_28;
  uint local_24;
  int local_20;
  byte local_1c;
  byte local_18;
  byte local_14;
  byte bStack_13;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048566c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00418cd0(&local_14,param_1,param_2);
  local_20 = 0;
  local_24 = 0;
  while (((local_24 < 0xfa && ((&DAT_004b3d25)[local_24 * 5] != -1)) &&
         (iVar4 = FUN_0043b420(&DAT_004b3d21 + local_24 * 5,(char *)&local_14), iVar4 == 0))) {
    local_24 = local_24 + 1;
  }
  if (local_24 < 0xfa) {
    if (param_4 == 0) {
      param_3 = '\x1a';
    }
    else if ((param_4 != 0) && (param_4 < 3)) {
      param_3 = '\x1b';
    }
    FUN_004065a0(&DAT_004b3d21 + local_24 * 5,&local_14);
    (&DAT_004b3d23)[local_24 * 5] = param_3;
    iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
    (&DAT_004b3d24)[local_24 * 5] =
         *(undefined1 *)(iVar4 + 0x640 + (uint)param_1 + (uint)param_2 * (uint)DAT_004b422c);
    (&DAT_004b3d25)[local_24 * 5] = param_4;
    iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
    *(char *)(iVar4 + 0x640 + (uint)param_1 + (uint)param_2 * (uint)DAT_004b422c) = param_3;
    if (param_3 == '\x11') {
      for (local_28 = -1; local_28 < '\x02'; local_28 = local_28 + '\x02') {
        if (((-1 < (int)((CONCAT11(bStack_13,local_14) & 0xff) + (int)local_28)) &&
            ((int)((CONCAT11(bStack_13,local_14) & 0xff) + (int)local_28) < (int)(uint)DAT_004b422c)
            ) && (iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4),
                 *(char *)(iVar4 + 0x640 + (CONCAT11(bStack_13,local_14) & 0xff) + (int)local_28 +
                          (uint)bStack_13 * (uint)DAT_004b422c) == '\x11')) {
          local_20 = 1;
          break;
        }
      }
      for (local_28 = -1; local_28 < '\x02'; local_28 = local_28 + '\x02') {
        if (((-1 < (int)((uint)bStack_13 + (int)local_28)) &&
            ((int)((uint)bStack_13 + (int)local_28) < (int)(uint)DAT_004b422d)) &&
           (iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4),
           *(char *)(iVar4 + 0x640 + (CONCAT11(bStack_13,local_14) & 0xff) +
                    ((uint)bStack_13 + (int)local_28) * (uint)DAT_004b422c) == '\x11')) {
          local_20 = 1;
          break;
        }
      }
    }
    if ((param_5 != 0) && (param_6 == 0)) {
      FUN_0045503f(&DAT_004b4250,local_14,bStack_13);
    }
    iVar4 = FUN_00455da8(0x4b4250);
    local_1c = param_1 - (char)(iVar4 / 0x30);
    iVar4 = FUN_00455dcf(0x4b4250);
    local_18 = param_2 - (char)(iVar4 / 0x30);
    if (param_4 < 4) {
      if (((param_4 == 0) || (param_4 == 2)) && (param_6 == 0)) {
        FUN_0047467a(&DAT_004b69b0,0x13,0);
      }
      iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
      *(byte *)(iVar4 + 8000 + (uint)param_1 + (uint)param_2 * (uint)DAT_004b422c) = param_4;
      FUN_00453b48(&DAT_004b4250,local_1c,local_18,1,1);
      if (param_6 == 0) {
        FUN_00403340(&DAT_004b1b18,1);
        FUN_0042c4e0();
      }
    }
    else {
      FUN_004032b0(local_12c);
      local_8 = 0;
      FUN_0041fb35(local_12c,(uint *)s_GATE_E5_0048bbb8);
      puVar5 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_0041fc89(local_12c,(uint)param_4 * 2 + -8,puVar5);
      FUN_004192c5(local_12c);
      local_130 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      for (local_134 = -1; local_134 < '\x02'; local_134 = local_134 + '\x01') {
        for (local_13c = -1; local_13c < '\x02'; local_13c = local_13c + '\x01') {
          if (((-1 < (int)((CONCAT11(bStack_13,local_14) & 0xff) + (int)local_13c)) &&
              ((int)((CONCAT11(bStack_13,local_14) & 0xff) + (int)local_13c) <
               (int)(uint)DAT_004b422c)) &&
             ((-1 < (int)((uint)bStack_13 + (int)local_134) &&
              ((int)((uint)bStack_13 + (int)local_134) < (int)(uint)DAT_004b422d)))) {
            puVar6 = (undefined4 *)
                     FUN_0047fa40(&DAT_004ae4a8,
                                  (((uint)bStack_13 + (int)local_134) * (uint)DAT_004b422c +
                                  (CONCAT11(bStack_13,local_14) & 0xff) + (int)local_13c) * 0x900,0,
                                  4);
            FUN_0047fcfd(local_130,puVar6,0x900);
          }
          local_130 = local_130 + 0x240;
        }
      }
      if (param_6 == 0) {
        if (param_3 == '\f') {
          FUN_0047467a(&DAT_004b69b0,0x10,0);
        }
        else if (param_3 == '\x0f') {
          FUN_0047467a(&DAT_004b69b0,0xf,0);
        }
        else if ((param_3 == '\x11') && (local_20 == 0)) {
          FUN_0047467a(&DAT_004b69b0,0x12,0);
          uVar3 = FUN_0042a910((undefined2 *)&DAT_004b0770);
          if ((uVar3 & 0x1000) != 0) {
            FUN_00403340(&DAT_004b1b18,0x1e);
            FUN_0042c4e0();
          }
        }
      }
      uVar8 = 3;
      uVar7 = 3;
      bVar1 = FUN_0047fad0(local_18,1);
      bVar2 = FUN_0047fad0(local_1c,1);
      FUN_00453b48(&DAT_004b4250,bVar2,bVar1,uVar7,uVar8);
      if ((((param_6 == 0) && (param_3 == '\x11')) && (local_20 != 0)) &&
         (uVar3 = FUN_0042a910((undefined2 *)&DAT_004b0770), (uVar3 & 0x1000) != 0)) {
        FUN_00403340(&DAT_004b1b18,0x32);
        FUN_0042c4e0();
      }
      local_8 = 0xffffffff;
      FUN_004032d0(local_12c);
    }
  }
  ExceptionList = local_10;
  return;
}

