/* Ghidra pseudocode, not original source. Address: 00437e2e */

undefined1 * __thiscall
FUN_00437e2e(void *this,byte *param_1,undefined1 *param_2,undefined1 param_3,char param_4)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  undefined1 uVar4;
  char cVar5;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar6;
  int iVar7;
  undefined1 *puVar8;
  undefined3 extraout_var_01;
  byte bVar9;
  uint uVar10;
  undefined4 uVar11;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined1 *local_38;
  char local_34;
  uint local_2c;
  uint local_28;
  int local_24;
  undefined1 *local_20;
  uint local_1c;
  undefined4 local_18;
  byte local_14;
  int local_c;
  int local_8;
  
  FUN_0045f710(&local_28);
  FUN_0045f710(&local_2c);
  local_24 = 1;
  bVar3 = FUN_00425af0(this,0x80);
  local_c = CONCAT31(extraout_var,bVar3);
  bVar3 = FUN_00406710((int)this);
  local_18 = CONCAT31(extraout_var_00,bVar3);
  iVar6 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
  local_20 = (undefined1 *)(iVar6 + 0x1900);
  local_14 = FUN_00435884(param_1);
  FUN_004065a0(&local_28,param_2);
  local_1c = CONCAT31(local_1c._1_3_,param_3);
  local_8 = 0;
  while ((iVar6 = FUN_0043b420((char *)&local_28,(char *)param_1), iVar6 == 0 && (local_24 != 0))) {
    iVar6 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
    uVar10 = (uint)DAT_004b422c;
    iVar7 = (local_28 >> 8 & 0xff) * uVar10;
    bVar9 = *(byte *)(iVar6 + 0x12c0 + (local_28 & 0xff) + iVar7);
    local_38 = (undefined1 *)(uint)bVar9;
    bVar2 = 0xff;
    puVar8 = (undefined1 *)CONCAT31((int3)((uint)iVar7 >> 8),bVar9);
    bVar9 = 0;
    while (bVar9 < 4) {
      puVar8 = FUN_004359f5((undefined1 *)&local_28,CONCAT31((int3)((uint)puVar8 >> 8),bVar9));
      puVar8 = FUN_004065a0(&local_2c,puVar8);
      uVar11 = extraout_ECX;
      if (((local_2c & 0xff) != 0xff) &&
         (((iVar6 = FUN_00437d59(this,(undefined1 *)&local_2c), iVar6 == 0 ||
           (iVar6 = FUN_0043b420((char *)&local_2c,(char *)param_1), iVar6 != 0)) ||
          (puVar8 = (undefined1 *)0x0, uVar11 = extraout_ECX_00, local_c != 0)))) {
        iVar6 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
        bVar1 = *(byte *)(iVar6 + 0x12c0 + (local_2c & 0xff) +
                         (local_2c >> 8 & 0xff) * (uint)DAT_004b422c);
        puVar8 = local_38;
        if ((undefined1 *)(uint)bVar1 < local_38) {
          uVar4 = FUN_00435991((byte *)&local_2c);
          puVar8 = (undefined1 *)FUN_0043f7cf(this,CONCAT31(extraout_var_01,uVar4));
          cVar5 = (char)puVar8;
          if (((uint)puVar8 & 0xff) <= (local_1c & 0xff)) {
            puVar8 = (undefined1 *)CONCAT31((int3)((uint)puVar8 >> 8),bVar1);
            local_38 = (undefined1 *)(uint)bVar1;
            local_34 = cVar5;
            bVar2 = bVar9;
          }
        }
        uVar11 = 0;
      }
      bVar9 = bVar9 + 1;
      uVar10 = CONCAT31((int3)((uint)uVar11 >> 8),bVar9);
    }
    if (bVar2 == 0xff) {
      local_24 = 0;
    }
    else {
      puVar8 = FUN_004359f5((undefined1 *)&local_28,CONCAT31((int3)(uVar10 >> 8),bVar2));
      FUN_004065a0(&local_28,puVar8);
      local_1c = CONCAT31(local_1c._1_3_,(char)local_1c - local_34);
      local_20[local_8] = bVar2;
    }
    local_8 = local_8 + 1;
  }
  if ((local_24 == 0) && (param_4 == '\x01')) {
    bVar9 = FUN_00435884((byte *)&local_28);
    if (bVar9 == 0xff) {
      FUN_00438178((byte *)&local_28,10,*(byte *)((int)this + 4));
    }
    else {
      FUN_00438178((byte *)&local_28,0x14,*(byte *)((int)this + 4));
    }
  }
  local_8 = local_8 + -1;
  if (local_8 < 0) {
    *local_20 = 0xff;
  }
  else {
    for (bVar9 = 0; (-1 < local_8 && ((int)(uint)bVar9 <= local_8)); bVar9 = bVar9 + 1) {
      cVar5 = local_20[bVar9];
      local_20[bVar9] = local_20[local_8] + 2 & 3;
      local_20[local_8] = cVar5 + 2U & 3;
      local_8 = local_8 + -1;
    }
  }
  return local_20;
}

