/* Ghidra pseudocode, not original source. Address: 0043eb1f */

void __cdecl FUN_0043eb1f(byte *param_1,HGLOBAL param_2,int param_3)

{
  bool bVar1;
  byte bVar2;
  undefined4 *puVar3;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar4;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  byte *pbVar5;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  undefined3 extraout_var_09;
  undefined3 extraout_var_10;
  undefined3 extraout_var_11;
  undefined3 extraout_var_12;
  undefined3 extraout_var_13;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  uint uVar6;
  undefined4 uVar7;
  byte local_908 [2304];
  undefined *local_8;
  
  puVar3 = (undefined4 *)FUN_0043e572(param_3);
  local_8 = &DAT_004b2c50 + param_3 * 0x24;
  FUN_0047fcfd(puVar3,(undefined4 *)local_908,0x900);
  bVar1 = FUN_00425af0(local_8,2);
  if (((CONCAT31(extraout_var,bVar1) != 0) &&
      (bVar1 = FUN_00425af0(&DAT_004b2c50 + param_3 * 0x24,4), CONCAT31(extraout_var_00,bVar1) != 0)
      ) && (iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + param_3 * 0x24)), iVar4 != 0)) {
    FUN_00430480(local_908,0x30,0x30,4);
  }
  bVar2 = FUN_004066e0(local_8,0x10);
  uVar7 = extraout_ECX;
  if ((CONCAT31(extraout_var_01,bVar2) != 0) &&
     (bVar2 = FUN_0041c2d0(0x4b3d08), uVar7 = extraout_ECX_00, 1 < (bVar2 & 3))) {
    FUN_0043053e(local_908,0x30,0x30,4,8,4);
    uVar7 = extraout_ECX_01;
  }
  FUN_0045137c(param_1,param_2,0x30,0x30,CONCAT31((int3)((uint)uVar7 >> 8),(undefined1)param_3),
               (undefined4 *)local_908);
  bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,8);
  if (((CONCAT31(extraout_var_02,bVar2) == 0) ||
      (bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,4), CONCAT31(extraout_var_03,bVar2) == 0)
      ) || (bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,2),
           CONCAT31(extraout_var_04,bVar2) == 0)) {
    bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,8);
    if ((CONCAT31(extraout_var_05,bVar2) == 0) ||
       (bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,2), CONCAT31(extraout_var_06,bVar2) == 0
       )) {
      bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,8);
      if ((CONCAT31(extraout_var_07,bVar2) == 0) ||
         (bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,4),
         CONCAT31(extraout_var_08,bVar2) == 0)) {
        bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,2);
        if ((CONCAT31(extraout_var_09,bVar2) == 0) ||
           (bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,4),
           CONCAT31(extraout_var_10,bVar2) == 0)) {
          bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,8);
          if (CONCAT31(extraout_var_11,bVar2) == 0) {
            bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,2);
            if (CONCAT31(extraout_var_12,bVar2) == 0) {
              bVar2 = FUN_004066e0(&DAT_004b2c50 + param_3 * 0x24,4);
              if (CONCAT31(extraout_var_13,bVar2) != 0) {
                uVar7 = 4;
                pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a3c0,0,4);
                iVar4 = 0x10;
                uVar6 = 0x10;
                bVar2 = FUN_0041c2d0(0x4b3d08);
                FUN_00451913(param_1 + (bVar2 & 1) * 0x18 + 4,param_2,uVar6,iVar4,pbVar5,uVar7);
              }
            }
            else {
              uVar7 = 4;
              pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a4c0,0,4);
              iVar4 = 0x10;
              uVar6 = 0x10;
              bVar2 = FUN_0041c2d0(0x4b3d08);
              FUN_00451913(param_1 + (bVar2 & 1) * 0x18 + 4,param_2,uVar6,iVar4,pbVar5,uVar7);
            }
          }
          else {
            uVar7 = 4;
            pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a2c0,0,4);
            iVar4 = 0x10;
            uVar6 = 0x10;
            bVar2 = FUN_0041c2d0(0x4b3d08);
            FUN_00451913(param_1 + (bVar2 & 1) * 0x18 + 4,param_2,uVar6,iVar4,pbVar5,uVar7);
          }
        }
        else {
          bVar2 = FUN_0041c2d0(0x4b3d08);
          if ((bVar2 & 1) == 0) {
            uVar7 = 4;
            pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a3c0,0,4);
            FUN_00451913(param_1 + 0x1c,param_2,0x10,0x10,pbVar5,uVar7);
          }
          else {
            uVar7 = 4;
            pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a4c0,0,4);
            FUN_00451913(param_1 + 4,param_2,0x10,0x10,pbVar5,uVar7);
          }
        }
      }
      else {
        bVar2 = FUN_0041c2d0(0x4b3d08);
        if ((bVar2 & 1) == 0) {
          uVar7 = 4;
          pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a3c0,0,4);
          FUN_00451913(param_1 + 0x1c,param_2,0x10,0x10,pbVar5,uVar7);
        }
        else {
          uVar7 = 4;
          pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a2c0,0,4);
          FUN_00451913(param_1 + 4,param_2,0x10,0x10,pbVar5,uVar7);
        }
      }
    }
    else {
      bVar2 = FUN_0041c2d0(0x4b3d08);
      if ((bVar2 & 1) == 0) {
        uVar7 = 4;
        pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a4c0,0,4);
        FUN_00451913(param_1 + 0x1c,param_2,0x10,0x10,pbVar5,uVar7);
      }
      else {
        uVar7 = 4;
        pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a2c0,0,4);
        FUN_00451913(param_1 + 4,param_2,0x10,0x10,pbVar5,uVar7);
      }
    }
  }
  else {
    bVar2 = FUN_0041c2d0(0x4b3d08);
    if ((bVar2 & 1) == 0) {
      uVar7 = 4;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a4c0,0,4);
      FUN_00451913(param_1 + 0x1c,param_2,0x10,0x10,pbVar5,uVar7);
    }
    else {
      uVar7 = 4;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a2c0,0,4);
      FUN_00451913(param_1 + 4,param_2,0x10,0x10,pbVar5,uVar7);
    }
  }
  return;
}

