/* Ghidra pseudocode, not original source. Address: 0044fc4b */

undefined2 * __cdecl
FUN_0044fc4b(undefined2 *param_1,undefined4 param_2,uint param_3,byte param_4,byte param_5)

{
  uint uVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined2 *puVar7;
  byte bVar8;
  char cVar9;
  byte bVar10;
  byte bVar11;
  char local_3c;
  char local_38;
  char local_30;
  char local_24;
  char cStack_23;
  undefined2 local_10;
  uint local_c;
  uint local_8;
  
  iVar4 = FUN_00451a93(0x4b4250);
  local_c = CONCAT31(local_c._1_3_,(char)param_2 - (char)(iVar4 / 0x30));
  iVar4 = FUN_00451aa4(0x4b4250);
  local_8 = CONCAT31(local_8._1_3_,(char)((uint)param_2 >> 8) - (char)(iVar4 / 0x30));
  iVar4 = FUN_00455e44(0x4b4250);
  uVar5 = iVar4 / 0x60;
  iVar4 = FUN_00455e6b(0x4b4250);
  uVar6 = iVar4 / 0x60;
  FUN_0045f710(&local_10);
  uVar2 = local_8;
  uVar1 = local_c;
  local_38 = (char)param_3;
  if (param_5 == 0xff) {
    if ((local_c & 0xff) < (uVar5 & 0xff)) {
      local_38 = '\x01';
    }
    else {
      local_38 = -local_38;
    }
    local_c._0_1_ = (char)local_c + local_38;
    if ((local_8 & 0xff) < (uVar6 & 0xff)) {
      local_3c = '\0';
    }
    else {
      local_3c = -(param_4 - 1);
    }
    local_8._0_1_ = (char)local_8 + local_3c;
  }
  else {
    puVar7 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_5 * 0x24));
    local_24 = (char)*puVar7;
    cStack_23 = (char)((ushort)*puVar7 >> 8);
    iVar4 = FUN_00451a93(0x4b4250);
    bVar10 = local_24 - (char)(iVar4 / 0x30);
    iVar4 = FUN_00451aa4(0x4b4250);
    bVar11 = cStack_23 - (char)(iVar4 / 0x30);
    if ((uVar1 & 0xff) < (uVar5 & 0xff)) {
      local_30 = '\x01';
    }
    else {
      local_30 = -local_38;
    }
    bVar8 = (char)local_c + local_30;
    local_c = CONCAT31(local_c._1_3_,bVar8);
    if ((uVar2 & 0xff) < (uVar6 & 0xff)) {
      cVar9 = '\0';
    }
    else {
      cVar9 = -(param_4 - 1);
    }
    bVar3 = (char)local_8 + cVar9;
    local_8 = CONCAT31(local_8._1_3_,bVar3);
    if ((((bVar8 <= bVar10) && ((uint)bVar10 < (uint)bVar8 + (param_3 & 0xff))) && (bVar3 <= bVar11)
        ) && ((uint)bVar11 < (uint)bVar3 + (uint)param_4)) {
      if (((uVar1 & 0xff) < (uVar5 & 0xff)) && ((param_3 & 0xff) <= (uVar1 & 0xff))) {
        local_c = CONCAT31(local_c._1_3_,bVar8 - (local_38 + '\x01'));
      }
      else if (((uVar5 & 0xff) <= (uVar1 & 0xff)) &&
              (iVar4 = FUN_00455e44(0x4b4250),
              (int)(param_3 & 0xff) < (int)(iVar4 / 0x30 - (uVar1 & 0xff)))) {
        local_c = CONCAT31(local_c._1_3_,(char)local_c + local_38 + '\x01');
      }
      do {
        while( true ) {
          if ((((uint)bVar10 < (local_c & 0xff)) ||
              ((local_c & 0xff) + (param_3 & 0xff) <= (uint)bVar10)) ||
             (((uint)bVar11 < (local_8 & 0xff) || ((local_8 & 0xff) + (uint)param_4 <= (uint)bVar11)
              ))) goto LAB_0044ffa8;
          if ((uVar6 & 0xff) <= (uVar2 & 0xff)) break;
          bVar8 = (char)local_8 + 1;
          local_8 = CONCAT31(local_8._1_3_,bVar8);
          iVar4 = FUN_00455e44(0x4b4250);
          if (iVar4 / 0x30 <= (int)((uint)bVar8 + (uint)param_4)) goto LAB_0044ffa8;
        }
        local_8._0_1_ = (char)local_8 + -1;
      } while ((char)local_8 != '\0');
    }
LAB_0044ffa8:
  }
  local_10 = CONCAT11((char)local_8,(char)local_c);
  *param_1 = local_10;
  return param_1;
}

