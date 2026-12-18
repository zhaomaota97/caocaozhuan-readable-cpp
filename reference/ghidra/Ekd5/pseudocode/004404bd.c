/* Ghidra pseudocode, not original source. Address: 004404bd */

void __thiscall FUN_004404bd(void *this,char param_1,byte param_2,byte param_3)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  byte *pbVar8;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  uint uVar9;
  uint uVar10;
  undefined *puVar11;
  undefined4 uVar12;
  undefined1 local_20;
  undefined1 local_1f;
  uint local_1c;
  HGLOBAL local_18;
  undefined *local_14;
  uint local_10;
  uint local_c;
  uint local_8;
  
  local_14 = &DAT_004a1b68 + *(int *)this * 0x48;
  FUN_0044fc4b((undefined2 *)&local_20,
               CONCAT22((short)((uint)local_14 >> 0x10),*(undefined2 *)((int)this + 6)),4,2,param_2)
  ;
  local_10 = CONCAT31(local_10._1_3_,local_20);
  local_c = CONCAT31(local_c._1_3_,local_1f);
  FUN_0041e5db();
  FUN_00453c17(&DAT_004b4250,(byte)local_10,(byte)local_c,4,2);
  FUN_0047d1f1(0,0x12,0x1f);
  uVar9 = local_10 & 0xff;
  iVar5 = FUN_00451a4f(0x4b4250);
  iVar5 = iVar5 + uVar9 * 0x30;
  iVar5 = (int)(iVar5 + (iVar5 >> 0x1f & 7U)) >> 3;
  uVar9 = iVar5 + 1;
  uVar10 = local_c & 0xff;
  iVar6 = FUN_00451a60(0x4b4250);
  local_18 = (HGLOBAL)(uVar10 * 0x30 + iVar6 + 4);
  MoveToXY(&DAT_00492f38,uVar9,(int)local_18);
  FUN_004403aa(this,1);
  FUN_0040ed36(&DAT_00492f38,4);
  FUN_0040ed0a(&DAT_00492f38,0);
  FUN_0040ec84(&DAT_00492f38,0x12);
  FUN_0040ecbc(&DAT_00492f38,0);
  MoveToXY(&DAT_00492f38,iVar5 + 10,(int)local_18);
  FUN_0041df70(this);
  FUN_0040faa0();
  FUN_004065d0((int)local_14);
  FUN_0040faa0();
  local_1c = 0;
  local_8 = 0;
  if (param_1 == '\0') {
    local_18 = (HGLOBAL)((int)local_18 + 0x14);
    FUN_0045119f(0,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x10));
  }
  else {
    switch(param_1) {
    case '\x01':
      local_1c = FUN_0043bc4b(&DAT_004b2c50 + (uint)param_2 * 0x24,(int)local_14,0,0);
      local_8 = FUN_0043b50d(this,1,(int)(&DAT_004b2c50 + (uint)param_2 * 0x24));
      local_18 = (HGLOBAL)((int)local_18 + 0x14);
      FUN_00450ed5(0,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x10),
                   *(int *)((int)this + 0x10) - local_1c,'\x01');
      break;
    case '\x02':
      iVar6 = FUN_00449bac(param_3);
      if (iVar6 == 0) {
        local_18 = (HGLOBAL)((int)local_18 + 0x14);
        FUN_0045119f(0,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x10));
      }
      else {
        iVar6 = 1;
        puVar11 = local_14;
        bVar1 = param_3;
        bVar2 = FUN_0041c2b0((int)this);
        local_1c = FUN_0043bfaa(&DAT_004b2c50 + (uint)param_2 * 0x24,
                                (int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24),puVar11,bVar1,iVar6);
        local_18 = (HGLOBAL)((int)local_18 + 0x14);
        FUN_00450ed5(0,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x10),
                     *(int *)((int)this + 0x10) - local_1c,'\x02');
      }
      local_8 = FUN_0043b73f(this,1,(int)(&DAT_004b2c50 + (uint)param_2 * 0x24),param_3);
      break;
    case '\x03':
      iVar6 = FUN_00449c55(param_3);
      if (iVar6 == 0) {
        local_18 = (HGLOBAL)((int)local_18 + 0x14);
        FUN_0045119f(0,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x10));
      }
      else {
        local_1c = FUN_0043c548(this,param_3,CONCAT31((int3)((uint)extraout_ECX >> 8),param_2),1);
        local_18 = (HGLOBAL)((int)local_18 + 0x14);
        FUN_00450ed5(0,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x10),
                     *(int *)((int)this + 0x10) + local_1c,'\x03');
      }
      local_8 = FUN_0043b73f(this,1,(int)(&DAT_004b2c50 + (uint)param_2 * 0x24),param_3);
      break;
    case '\x04':
      cVar4 = FUN_00409540((int)(&DAT_004a1140 + (uint)param_3 * 0x19));
      if (cVar4 == '?') {
        local_1c = FUN_0043c42e(this,(uint)param_3);
        local_18 = (HGLOBAL)((int)local_18 + 0x14);
        uVar7 = FUN_00450ed5(0,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x10),
                             *(int *)((int)this + 0x10) + local_1c,'\x04');
        uVar12 = extraout_ECX_00;
      }
      else {
        bVar1 = FUN_0041dd70((int)(&DAT_004a1140 + (uint)param_3 * 0x19));
        local_1c = (uint)bVar1;
        local_18 = (HGLOBAL)((int)local_18 + 0x14);
        uVar7 = FUN_0045119f(0,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x10));
        uVar12 = extraout_ECX_01;
      }
      iVar6 = FUN_0041c4e9(CONCAT31((int3)((uint)uVar12 >> 8),param_3),
                           CONCAT31((int3)((uint)uVar7 >> 8),*(undefined1 *)((int)this + 4)),1);
      local_8 = -(uint)(iVar6 != 0) & 100;
    }
  }
  uVar12 = 4;
  pbVar8 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x180,0,4);
  FUN_00451913((byte *)(uVar9 * 8 + 8),local_18,0x18,0x18,pbVar8,uVar12);
  if ((param_1 == '\0') || (param_1 == '\x01')) {
    local_18 = (HGLOBAL)((int)local_18 + 0x18);
    FUN_0045119f(1,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x14));
  }
  else if (param_1 == '\x02') {
    bVar3 = FUN_00449c36(param_3);
    if (CONCAT31(extraout_var,bVar3) == 0) {
      local_18 = (HGLOBAL)((int)local_18 + 0x18);
      FUN_0045119f(1,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x14));
    }
    else {
      iVar6 = 1;
      puVar11 = local_14;
      bVar1 = param_3;
      bVar2 = FUN_0041c2b0((int)this);
      local_1c = FUN_0043bfaa(&DAT_004b2c50 + (uint)param_2 * 0x24,
                              (int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24),puVar11,bVar1,iVar6);
      local_18 = (HGLOBAL)((int)local_18 + 0x18);
      FUN_00450ed5(1,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x14),
                   *(int *)((int)this + 0x14) - local_1c,'\x02');
    }
  }
  else if (param_1 == '\x03') {
    iVar6 = FUN_00449c7a(param_3);
    if (iVar6 == 0) {
      local_18 = (HGLOBAL)((int)local_18 + 0x18);
      FUN_0045119f(1,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x14));
    }
    else {
      local_1c = FUN_0043c548(this,param_3,CONCAT31((int3)((uint)extraout_EDX >> 8),param_2),1);
      local_18 = (HGLOBAL)((int)local_18 + 0x18);
      FUN_00450ed5(1,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x14),
                   *(int *)((int)this + 0x14) + local_1c,'\x03');
    }
  }
  else if (param_1 == '\x04') {
    cVar4 = FUN_00409540((int)(&DAT_004a1140 + (uint)param_3 * 0x19));
    if (cVar4 == '@') {
      local_1c = FUN_0043c42e(this,CONCAT31((int3)((uint)extraout_EDX_00 >> 8),param_3));
      local_18 = (HGLOBAL)((int)local_18 + 0x18);
      FUN_00450ed5(1,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x14),
                   *(int *)((int)this + 0x14) + local_1c,'\x04');
    }
    else {
      local_18 = (HGLOBAL)((int)local_18 + 0x18);
      FUN_0045119f(1,uVar9 * 8 + 0x28,(int)local_18,local_14,*(uint *)((int)this + 0x14));
    }
  }
  uVar12 = 4;
  pbVar8 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x3c0,0,4);
  FUN_00451913((byte *)(uVar9 * 8 + 8),local_18,0x18,0x18,pbVar8,uVar12);
  FUN_0040ed0a(&DAT_00492f38,0);
  local_18 = (HGLOBAL)((int)local_18 + 0x1b);
  MoveToXY(&DAT_00492f38,uVar9,(int)local_18);
  if (param_1 == '\0') {
    FUN_00435991((byte *)((int)this + 6));
    MoveToXY(&DAT_00492f38,iVar5 + 2,(int)local_18);
    bVar3 = FUN_0043ff54((int)this);
    if (CONCAT31(extraout_var_00,bVar3) == 0) {
      bVar3 = FUN_00406710((int)this);
      if (CONCAT31(extraout_var_01,bVar3) == 0) {
        FUN_0040ec84(&DAT_00492f38,0x35);
        FUN_0040faa0();
        MoveToXY(&DAT_00492f38,iVar5 + 0xc,(int)local_18);
      }
      else {
        FUN_0040ec84(&DAT_00492f38,0x24);
        FUN_0040faa0();
        MoveToXY(&DAT_00492f38,iVar5 + 0xc,(int)local_18);
      }
    }
    else {
      FUN_0040ec84(&DAT_00492f38,0x12);
      FUN_0040faa0();
      MoveToXY(&DAT_00492f38,iVar5 + 7,(int)local_18);
      FUN_0040ec84(&DAT_00492f38,0x12);
      cVar4 = FUN_00406650((int)local_14);
      if (cVar4 == -1) {
        FUN_0040faa0();
      }
      else {
        FUN_00406650((int)local_14);
        FUN_0040faa0();
      }
      MoveToXY(&DAT_00492f38,iVar5 + 0xc,(int)local_18);
    }
    FUN_0040ec84(&DAT_00492f38,0x53);
    FUN_0040faa0();
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0043f84d(this);
    FUN_0040faa0();
  }
  else {
    FUN_00440e89(uVar9,(int)local_18,local_1c,local_8,param_1,param_3);
  }
  FUN_0040ed0a(&DAT_00492f38,0);
  FUN_00453e81(&DAT_004b4250,1);
  FUN_0041e5f6();
  return;
}

