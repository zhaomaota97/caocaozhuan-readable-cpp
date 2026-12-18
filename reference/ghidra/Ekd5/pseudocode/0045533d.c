/* Ghidra pseudocode, not original source. Address: 0045533d */

byte __thiscall FUN_0045533d(void *this,byte param_1,char param_2,char param_3,byte param_4)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  bool bVar4;
  bool bVar5;
  undefined1 *puVar6;
  undefined4 *puVar7;
  char *pcVar8;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  void *pvVar9;
  void *extraout_ECX_01;
  void *extraout_ECX_02;
  undefined2 uVar10;
  void *extraout_ECX_03;
  void *extraout_ECX_04;
  void *extraout_ECX_05;
  void *extraout_ECX_06;
  void *extraout_ECX_07;
  void *extraout_ECX_08;
  uint uVar11;
  ushort local_14 [2];
  uint local_10;
  int local_c;
  int local_8;
  
  local_c = 1;
  local_8 = 0;
  FUN_0045f710(&local_10);
  FUN_0045f710(local_14);
  cVar1 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
  if ((cVar1 == '\a') || (bVar2 = DAT_004b2c28, (DAT_004b4230 & 4) != 0)) {
    if ((param_3 == '\x03') || (param_3 == '\x04')) {
      local_8 = 1;
    }
    puVar6 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    FUN_004065a0(local_14,puVar6);
    uVar3 = 0xff;
    uVar11 = 0x640;
    puVar7 = (undefined4 *)FUN_0047fa40(&DAT_004aeb38,0x12c0,0,4);
    FUN_0047fd13(puVar7,uVar11,uVar3);
    bVar2 = FUN_00436586(&DAT_004b2c50 + (uint)param_1 * 0x24,(byte *)local_14,
                         CONCAT31((int3)((uint)extraout_ECX >> 8),param_2),local_8 != 0,'\0');
    if (param_2 != -1) {
      FUN_004539dc(&DAT_004b4250,(uint)local_14[0],param_2,local_8);
    }
    FUN_00453b13(this);
    pvVar9 = (void *)CONCAT31((int3)((uint)extraout_ECX_00 >> 8),param_1);
    DAT_004b5dd8 = param_1;
    if (bVar2 == 0xff) {
      if (local_8 == 0) {
        FUN_0042f699(2);
        pvVar9 = extraout_ECX_02;
      }
      else {
        FUN_0042f699(2);
        pvVar9 = extraout_ECX_01;
      }
      local_c = 0;
    }
    if (param_3 == '\x01') {
      uVar3 = FUN_0043f917((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      *(undefined1 *)((int)this + 0x61) = uVar3;
      pvVar9 = this;
    }
    else if ((param_3 == '\x02') || (param_3 == '\x03')) {
      uVar3 = FUN_00425b50((int)(&DAT_004af4c0 + (uint)param_4 * 0x46));
      *(undefined1 *)((int)this + 0x61) = uVar3;
      pvVar9 = this;
    }
    while (uVar10 = (undefined2)((uint)pvVar9 >> 0x10), local_c != 0) {
      puVar6 = FUN_004541a9(this,param_3,param_4);
      FUN_004065a0(&local_10,puVar6);
      FUN_0047eac4();
      if ((local_10 & 0xff) == 0xff) {
        local_c = 0;
        bVar2 = 0xff;
        uVar10 = 0;
        break;
      }
      pcVar8 = (char *)FUN_0047fa40(&DAT_004aeb38,
                                    (local_10 & 0xff) + 0x12c0 +
                                    (local_10 >> 8 & 0xff) * (uint)DAT_004b422c,0,4);
      if (*pcVar8 == -1) {
        FUN_0047467a(&DAT_004b69b0,2,1);
        FUN_0042f699(2);
        pvVar9 = extraout_ECX_08;
      }
      else {
        bVar2 = FUN_00435884((byte *)&local_10);
        pvVar9 = extraout_ECX_03;
        if (bVar2 != 0xff) {
          if (local_8 == 0) {
            bVar4 = FUN_00406710((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
            bVar5 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
            if (CONCAT31(extraout_var_01,bVar4) == CONCAT31(extraout_var_02,bVar5)) {
              FUN_0047467a(&DAT_004b69b0,2,1);
              FUN_0042f699(2);
              bVar2 = 0xff;
              pvVar9 = extraout_ECX_07;
            }
            else {
              local_c = 0;
              pvVar9 = extraout_ECX_06;
            }
          }
          else {
            bVar4 = FUN_00406710((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
            bVar5 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
            if (CONCAT31(extraout_var,bVar4) == CONCAT31(extraout_var_00,bVar5)) {
              local_c = 0;
              pvVar9 = extraout_ECX_04;
            }
            else {
              FUN_0047467a(&DAT_004b69b0,2,1);
              FUN_0042f699(2);
              bVar2 = 0xff;
              pvVar9 = extraout_ECX_05;
            }
          }
        }
      }
    }
    FUN_004539dc(&DAT_004b4250,CONCAT22(uVar10,local_14[0]),0xff,0);
    FUN_0045461c(this);
    FUN_00453b13(this);
    if (bVar2 == 0xff) {
      FUN_0047467a(&DAT_004b69b0,1,1);
      FUN_0042c600();
    }
    *(undefined1 *)((int)this + 0x61) = 0;
    *(undefined4 *)((int)this + 0x1b78) = 0;
    FUN_0042b81b(0);
  }
  return bVar2;
}

