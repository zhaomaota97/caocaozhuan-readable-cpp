/* Ghidra pseudocode, not original source. Address: 00420422 */

undefined4 __cdecl FUN_00420422(undefined1 param_1,byte param_2,byte param_3,int param_4)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  bool bVar4;
  int iVar5;
  byte *pbVar6;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  int iVar7;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  uint uVar8;
  undefined4 *puVar9;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  bool bVar10;
  undefined4 local_10;
  
  local_10 = 1;
  cVar1 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
  bVar10 = cVar1 != '\a';
  puVar9 = (undefined4 *)(&DAT_004b2c50 + (uint)param_2 * 0x24);
  iVar5 = FUN_0045f670(puVar9);
  switch(param_1) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
    pbVar6 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_3 * 0x24));
    uVar2 = FUN_00435991(pbVar6);
    iVar5 = FUN_00420ab6(uVar2);
    if (iVar5 == 0) {
      if (param_4 != 0) {
        FUN_0042f699(2);
      }
      local_10 = 0;
    }
    break;
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
    pbVar6 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_3 * 0x24));
    bVar3 = FUN_00435991(pbVar6);
    iVar5 = FUN_00420b17(bVar3);
    if (iVar5 == 0) {
      if (param_4 != 0) {
        FUN_0042f699(2);
      }
      local_10 = 0;
    }
    break;
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
    pbVar6 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_3 * 0x24));
    uVar2 = FUN_00435991(pbVar6);
    iVar5 = FUN_00420b42(uVar2);
    if (iVar5 == 0) {
      if (param_4 != 0) {
        FUN_0042f699(2);
      }
      local_10 = 0;
    }
    break;
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
    pbVar6 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_3 * 0x24));
    bVar3 = FUN_00435991(pbVar6);
    iVar5 = FUN_00420b98(bVar3);
    if (iVar5 == 0) {
      if (param_4 != 0) {
        FUN_0042f699(2);
      }
      local_10 = 0;
    }
    break;
  case 0x14:
    if (bVar10) {
      iVar7 = FUN_00472c90((int)puVar9);
      iVar5 = FUN_0040721b(&DAT_004a1b68 + iVar5 * 0x48,extraout_EDX);
      if (iVar7 == iVar5) {
        local_10 = 0;
      }
    }
    break;
  case 0x16:
    if (bVar10) {
      iVar7 = FUN_00472840((int)puVar9);
      iVar5 = FUN_0040724a(&DAT_004a1b68 + iVar5 * 0x48,extraout_EDX_00);
      if (iVar7 == iVar5) {
        local_10 = 0;
      }
    }
    break;
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
    if ((bVar10) && (uVar8 = FUN_00420bbd(param_1,(uint)param_3), (uVar8 & 0xff) == 2)) {
      local_10 = 0;
    }
    break;
  case 0x1f:
  case 0x20:
    if ((bVar10) &&
       (bVar3 = FUN_004066e0(&DAT_004b2c50 + (uint)param_3 * 0x24,8),
       CONCAT31(extraout_var,bVar3) != 0)) {
      local_10 = 0;
    }
    break;
  case 0x21:
  case 0x22:
    if ((bVar10) &&
       (bVar3 = FUN_004066e0(&DAT_004b2c50 + (uint)param_3 * 0x24,0x10),
       CONCAT31(extraout_var_00,bVar3) != 0)) {
      local_10 = 0;
    }
    break;
  case 0x23:
  case 0x24:
    if ((bVar10) &&
       (bVar3 = FUN_004066e0(&DAT_004b2c50 + (uint)param_3 * 0x24,2),
       CONCAT31(extraout_var_01,bVar3) != 0)) {
      local_10 = 0;
    }
    break;
  case 0x25:
    if ((bVar10) &&
       (bVar3 = FUN_004066e0(&DAT_004b2c50 + (uint)param_3 * 0x24,4),
       CONCAT31(extraout_var_02,bVar3) != 0)) {
      local_10 = 0;
    }
    break;
  case 0x27:
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x2b:
    if (bVar10) {
      iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_3 * 0x24));
      iVar7 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_3 * 0x24));
      iVar7 = FUN_0040721b(&DAT_004a1b68 + iVar7 * 0x48,extraout_EDX_01);
      if (iVar5 == iVar7) {
        local_10 = 0;
      }
    }
    break;
  case 0x2c:
  case 0x2d:
    if (bVar10) {
      iVar5 = FUN_00472840((int)(&DAT_004b2c50 + (uint)param_3 * 0x24));
      iVar7 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_3 * 0x24));
      iVar7 = FUN_0040724a(&DAT_004a1b68 + iVar7 * 0x48,extraout_EDX_02);
      if (iVar5 == iVar7) {
        local_10 = 0;
      }
    }
    break;
  case 0x2e:
  case 0x2f:
    if ((bVar10) &&
       (cVar1 = FUN_0041e030((int)(&DAT_004b2c50 + (uint)param_3 * 0x24)), cVar1 == '\0')) {
      local_10 = 0;
    }
    break;
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
    if ((bVar10) && (uVar8 = FUN_00420bbd(param_1,(uint)param_3), 3 < (uVar8 & 0xff))) {
      local_10 = 0;
    }
    break;
  case 0x39:
    if (param_2 == param_3) {
      if (param_4 != 0) {
        FUN_0042f699(2);
      }
      local_10 = 0;
    }
    else if (((bVar10) &&
             (bVar4 = FUN_00425af0(&DAT_004b2c50 + (uint)param_3 * 0x24,4),
             CONCAT31(extraout_var_03,bVar4) == 0)) &&
            (bVar4 = FUN_00425af0(&DAT_004b2c50 + (uint)param_3 * 0x24,2),
            CONCAT31(extraout_var_04,bVar4) == 0)) {
      local_10 = 0;
    }
    else if ((bVar10) &&
            (bVar10 = FUN_0043ff54((int)(&DAT_004b2c50 + (uint)param_3 * 0x24)),
            CONCAT31(extraout_var_05,bVar10) != 0)) {
      local_10 = 0;
    }
    break;
  case 0x3d:
    if ((bVar10) && (uVar8 = FUN_00420bbd(0x35,(uint)param_3), 3 < (uVar8 & 0xff))) {
      local_10 = 0;
    }
  }
  return local_10;
}

