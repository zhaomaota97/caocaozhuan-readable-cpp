/* Ghidra pseudocode, not original source. Address: 00438a20 */

uint __thiscall FUN_00438a20(void *this,byte param_1,uint param_2)

{
  bool bVar1;
  bool bVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar7;
  undefined3 extraout_var_01;
  int iVar8;
  undefined2 extraout_var_02;
  undefined2 *puVar9;
  undefined4 *puVar10;
  undefined4 uVar11;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined2 extraout_var_03;
  uint uVar12;
  undefined1 uVar13;
  undefined2 local_94 [2];
  byte *local_90;
  byte local_8c [116];
  uint local_18;
  undefined *local_14;
  uint local_10;
  uint local_c;
  byte local_8;
  undefined3 uStack_7;
  
  local_c = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
  local_10 = 0;
  if ((param_1 != 0xff) && (param_1 < 0x73)) {
    bVar1 = FUN_00406710((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    bVar2 = FUN_00406710((int)this);
    if (CONCAT31(extraout_var,bVar1) != CONCAT31(extraout_var_00,bVar2)) {
      local_14 = &DAT_004a1b68 + local_c * 0x48;
      local_18 = FUN_0043bc4b(this,(int)local_14,0,0);
      uVar7 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      if (local_18 < uVar7) {
        uVar12 = local_18 * 10;
        uVar7 = FUN_0040721b(local_14,extraout_EDX);
        if (uVar12 / uVar7 == 0) {
          iVar8 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
          uVar7 = FUN_0040721b(&DAT_004a1b68 + local_c * 0x48,extraout_EDX_00);
          if ((uint)(iVar8 * 100) / uVar7 < 0x29) {
            local_10 = 0x10;
          }
          else {
            cVar3 = FUN_00425ad0((int)this);
            if (cVar3 == '\x01') {
              local_10 = 10;
            }
            else {
              local_10 = 2;
            }
          }
        }
        else {
          local_10 = 0x10;
        }
      }
      else {
        local_10 = 0x50;
      }
    }
  }
  bVar4 = FUN_004066e0(&DAT_004b2c50 + (uint)param_1 * 0x24,8);
  if (CONCAT31(extraout_var_01,bVar4) != 0) {
    local_10 = local_10 + 8;
  }
  if ((local_10 != 0) && (local_c < 0xae)) {
    iVar8 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    uVar6 = FUN_00406630(0x492f90);
    if ((iVar8 == CONCAT22(extraout_var_02,uVar6)) || (param_1 == 0x23)) {
      local_10 = local_10 + 8;
    }
    else {
      local_10 = local_10 + 4;
    }
  }
  if ((local_10 < 0x4b) && (iVar8 = FUN_0043ffed(this), iVar8 != 0)) {
    local_10 = 0;
  }
  else {
    bVar4 = FUN_00407818(&DAT_004a1b68 + *(int *)this * 0x48);
    _local_8 = CONCAT31(uStack_7,bVar4);
    if ((bVar4 != 0xff) && (bVar4 != 0)) {
      local_90 = local_8c;
      local_90 = FUN_00435aad(this,(uint)bVar4,param_1,'\x01',bVar4,local_8c,0xff,0xff);
      local_10 = FUN_00438d96(local_90,local_10,0,*(byte *)((int)this + 4),0xff);
    }
    if (local_10 != 0) {
      puVar9 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
      local_94[0] = *puVar9;
      uVar5 = FUN_0043f8be((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24),
                           CONCAT22(extraout_var_03,local_94[0]));
      uVar13 = 0;
      uVar7 = 0x640;
      puVar10 = (undefined4 *)FUN_0047fa40(&DAT_004aab68,0xc80,0,4);
      uVar11 = FUN_0047fd13(puVar10,uVar7,uVar13);
      FUN_00436586(&DAT_004b2c50 + (uint)param_1 * 0x24,(byte *)local_94,
                   CONCAT31((int3)((uint)uVar11 >> 8),uVar5),0x80,'\x01');
      iVar8 = FUN_0047fa40(&DAT_004aab68,0xc80,0,4);
      if ((*(char *)(iVar8 + (param_2 & 0xff) + (param_2 >> 8 & 0xff) * (uint)DAT_004b422c) ==
           '\x01') && (1 < local_10)) {
        local_10 = local_10 - 1;
      }
    }
  }
  return local_10;
}

