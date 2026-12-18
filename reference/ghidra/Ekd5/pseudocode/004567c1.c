/* Ghidra pseudocode, not original source. Address: 004567c1 */

void FUN_004567c1(byte param_1,byte param_2,byte param_3,int param_4)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  uint uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  char local_140;
  char local_13c;
  char local_138;
  char local_130;
  undefined4 *local_12c;
  int local_128 [65];
  byte local_24;
  byte local_20;
  int local_1c;
  uint local_18;
  byte local_14;
  byte bStack_13;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485682;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00418cd0(&local_14,param_1,param_2);
  local_1c = 1;
  local_18 = local_18 & 0xffffff00;
  while( true ) {
    if (0xf9 < (local_18 & 0xff)) {
      ExceptionList = local_10;
      return;
    }
    if ((((&DAT_004b3d21)[(local_18 & 0xff) * 5] == param_1) &&
        ((&DAT_004b3d22)[(local_18 & 0xff) * 5] == param_2)) &&
       ((&DAT_004b3d25)[(local_18 & 0xff) * 5] == param_3)) break;
    local_18 = CONCAT31(local_18._1_3_,(char)local_18 + '\x01');
  }
  if (param_4 != 0) {
    FUN_0045503f(&DAT_004b4250,local_14,bStack_13);
  }
  iVar4 = FUN_00455da8(0x4b4250);
  local_24 = param_1 - (char)(iVar4 / 0x30);
  iVar4 = FUN_00455dcf(0x4b4250);
  local_20 = param_2 - (char)(iVar4 / 0x30);
  if (param_3 < 4) {
    iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
    *(undefined1 *)(iVar4 + 8000 + (uint)param_1 + (uint)param_2 * (uint)DAT_004b422c) = 0xff;
    FUN_00453b48(&DAT_004b4250,local_24,local_20,1,1);
  }
  else {
    FUN_004032b0(local_128);
    local_8 = 0;
    FUN_0041fb35(local_128,(uint *)s_GATE_E5_0048bbb8);
    puVar5 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_0041fc89(local_128,(uint)param_3 * 2 + -7,puVar5);
    FUN_004192c5(local_128);
    local_12c = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    for (local_130 = -1; local_130 < '\x02'; local_130 = local_130 + '\x01') {
      for (local_138 = -1; local_138 < '\x02'; local_138 = local_138 + '\x01') {
        if (((-1 < (int)((CONCAT11(bStack_13,local_14) & 0xff) + (int)local_138)) &&
            ((int)((CONCAT11(bStack_13,local_14) & 0xff) + (int)local_138) < (int)(uint)DAT_004b422c
            )) && ((-1 < (int)((uint)bStack_13 + (int)local_130) &&
                   ((int)((uint)bStack_13 + (int)local_130) < (int)(uint)DAT_004b422d)))) {
          puVar6 = (undefined4 *)
                   FUN_0047fa40(&DAT_004ae4a8,
                                (((uint)bStack_13 + (int)local_130) * (uint)DAT_004b422c +
                                (CONCAT11(bStack_13,local_14) & 0xff) + (int)local_138) * 0x900,0,4)
          ;
          FUN_0047fcfd(local_12c,puVar6,0x900);
        }
        local_12c = local_12c + 0x240;
      }
    }
    if ((&DAT_004b3d23)[(local_18 & 0xff) * 5] == '\x11') {
      for (local_13c = -1; local_13c < '\x02'; local_13c = local_13c + '\x02') {
        if (((-1 < (int)((CONCAT11(bStack_13,local_14) & 0xff) + (int)local_13c)) &&
            ((int)((CONCAT11(bStack_13,local_14) & 0xff) + (int)local_13c) < (int)(uint)DAT_004b422c
            )) && (iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4),
                  *(char *)(iVar4 + 0x640 + (CONCAT11(bStack_13,local_14) & 0xff) + (int)local_13c +
                           (uint)bStack_13 * (uint)DAT_004b422c) == '\x11')) {
          local_1c = 0;
          break;
        }
      }
      for (local_140 = -1; local_140 < '\x02'; local_140 = local_140 + '\x02') {
        if (((-1 < (int)((uint)bStack_13 + (int)local_140)) &&
            ((int)((uint)bStack_13 + (int)local_140) < (int)(uint)DAT_004b422d)) &&
           (iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4),
           *(char *)(iVar4 + 0x640 + (CONCAT11(bStack_13,local_14) & 0xff) +
                    ((uint)bStack_13 + (int)local_140) * (uint)DAT_004b422c) == '\x11')) {
          local_1c = 0;
          break;
        }
      }
      if (local_1c == 0) {
        FUN_0047467a(&DAT_004b69b0,0x12,0);
        uVar3 = FUN_0042a910((undefined2 *)&DAT_004b0770);
        if ((uVar3 & 0x1000) != 0) {
          FUN_00403340(&DAT_004b1b18,0x1e);
          FUN_0042c4e0();
        }
      }
    }
    uVar9 = 3;
    uVar8 = 3;
    bVar1 = FUN_0047fad0(local_20,1);
    bVar2 = FUN_0047fad0(local_24,1);
    FUN_00453b48(&DAT_004b4250,bVar2,bVar1,uVar8,uVar9);
    if ((((&DAT_004b3d23)[(local_18 & 0xff) * 5] == '\x11') && (local_1c != 0)) &&
       (uVar3 = FUN_0042a910((undefined2 *)&DAT_004b0770), (uVar3 & 0x1000) != 0)) {
      FUN_00403340(&DAT_004b1b18,0x32);
      FUN_0042c4e0();
    }
    local_8 = 0xffffffff;
    FUN_004032d0(local_128);
  }
  uVar7 = local_18 & 0xff;
  iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
  *(undefined *)(iVar4 + 0x640 + (uint)param_1 + (uint)param_2 * (uint)DAT_004b422c) =
       (&DAT_004b3d24)[uVar7 * 5];
  (&DAT_004b3d21)[(local_18 & 0xff) * 5] = 0xff;
  (&DAT_004b3d22)[(local_18 & 0xff) * 5] = 0xff;
  (&DAT_004b3d23)[(local_18 & 0xff) * 5] = 0xff;
  (&DAT_004b3d24)[(local_18 & 0xff) * 5] = 0xff;
  (&DAT_004b3d25)[(local_18 & 0xff) * 5] = 0xff;
  ExceptionList = local_10;
  return;
}

