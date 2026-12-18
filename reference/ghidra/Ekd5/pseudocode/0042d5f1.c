/* Ghidra pseudocode, not original source. Address: 0042d5f1 */

/* WARNING: Removing unreachable block (ram,0x0042ddd1) */
/* WARNING: Removing unreachable block (ram,0x0042dde2) */

undefined4 __cdecl FUN_0042d5f1(ushort *param_1,uint param_2,uint param_3)

{
  bool bVar1;
  char cVar2;
  ushort uVar3;
  undefined3 extraout_var;
  undefined *puVar4;
  int *piVar5;
  undefined3 extraout_var_00;
  int iVar6;
  uint uVar7;
  byte *pbVar8;
  int iVar9;
  bool bVar10;
  bool bVar11;
  undefined4 local_96c;
  byte *local_964;
  byte *local_960;
  ushort *local_95c;
  byte *local_954;
  HGLOBAL local_950;
  byte *local_94c;
  int local_92c;
  byte local_928 [2304];
  uint local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  ushort *local_14;
  uint local_10;
  int local_c;
  uint local_8;
  
  bVar1 = FUN_0040b922();
  if ((CONCAT31(extraout_var,bVar1) == 0) || (0x1ff < param_2)) {
    bVar1 = false;
    local_954 = (byte *)0x0;
    local_20 = FUN_00455e6b(0x4b4250);
    local_8 = FUN_00455e44(0x4b4250);
    if (param_2 < 0x200) {
      local_95c = (ushort *)FUN_0040be60(param_2);
    }
    else {
      local_95c = (ushort *)0x0;
    }
    if (DAT_004b1b24 != local_95c) {
      DAT_0048c81c = (uint)(DAT_0048c81c == 0);
      DAT_004b1b24 = local_95c;
    }
    if (param_2 == 0) {
      DAT_0048c81c = 1;
    }
    local_28 = (uint)(param_2 < 0x200);
    if (local_28 == 0) {
      local_94c = (byte *)((local_8 >> 1) - 0xa0);
      local_950 = (HGLOBAL)((local_20 - 0x5aU >> 1) - 0x10);
    }
    else {
      if (DAT_0048c81c == 0) {
        local_960 = (byte *)(local_8 - 0x1c0);
      }
      else {
        local_960 = (byte *)0x10;
      }
      local_94c = local_960;
      puVar4 = FUN_004289f8(local_95c);
      if (puVar4 == (undefined *)0x0) {
        local_18 = 0;
        local_c = 0;
      }
      else {
        puVar4 = FUN_004289f8(local_95c);
        local_18 = *(int *)(puVar4 + 4);
        piVar5 = (int *)FUN_004289f8(local_95c);
        local_c = *piVar5;
      }
      if ((int)(local_20 - 0x28U >> 1) < local_18) {
        local_950 = (HGLOBAL)0x38;
      }
      else {
        bVar10 = FUN_0041a0a4((int *)&DAT_00496f38);
        if (CONCAT31(extraout_var_00,bVar10) == 0) {
          local_950 = (HGLOBAL)(local_20 + -0xa2);
        }
        else {
          local_950 = (HGLOBAL)(local_20 + -0x70);
        }
      }
    }
    local_10 = (param_3 & 0xc0) >> 6;
    bVar10 = local_28 != 0;
    FUN_0042c557();
    FUN_0041e5db();
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ecbc(&DAT_00492f38,0);
    if (local_28 == 0) {
      FUN_004735bb(&DAT_004b6930,local_94c,local_950,0x150,0x90,0);
    }
    else {
      iVar9 = FUN_00428a69(local_95c);
      if (iVar9 != 0xff) {
        FUN_0047d1f1(4,0x1f,0);
        if (iVar9 == 3) {
          local_964 = (byte *)(local_c + -0x10);
        }
        else {
          local_964 = (byte *)(local_c + 0x28);
        }
        local_954 = local_964;
        FUN_0047e251((int)local_964,local_18 + -0x10,0x18,0x18,(char *)local_928);
        iVar6 = FUN_0047fa40(&DAT_004aeb50,0x840,0,4);
        FUN_0047e09b(local_964,(HGLOBAL)(local_18 + -0x10),0x18,0x18,
                     (byte *)(iVar6 + (-(uint)(iVar9 != 1) & 0x240)));
        bVar1 = true;
      }
      FUN_004735bb(&DAT_004b6930,local_94c,local_950,0x1b0,0x60,0);
      FUN_0047d1f1(4,0x1f,0);
      uVar7 = FUN_004075a7(local_95c);
      FUN_0041e8e1(local_94c + (-(uint)(DAT_0048c81c != 0) & 0xfffffea0) + 0x168,
                   (HGLOBAL)((int)local_950 + 8),uVar7);
      FUN_0040ec84(&DAT_00492f38,0x3a);
      MoveToXY(&DAT_00492f38,
               (int)(local_94c + (-(uint)(DAT_0048c81c != 0) & 0x50) + 0x10 +
                    ((int)(local_94c + (-(uint)(DAT_0048c81c != 0) & 0x50) + 0x10) >> 0x1f & 7)) >>
               3,(int)local_950 + 6);
      FUN_00407757((int)local_95c);
      FUN_0040faa0();
      FUN_0041e6a3((int)(local_94c + (-(uint)(DAT_0048c81c != 0) & 0x50) + 0x20),
                   (int)local_950 + 0x1a,0x120,0x40,0,0x12);
      FUN_0047d1f1(4,0x1f,0);
      pbVar8 = (byte *)FUN_0047fa40(&DAT_004aeb50,
                                    (-(uint)(DAT_0048c81c != 0) & 0xffffff00) + 0x199c0,0,4);
      FUN_0047e09b(local_94c + (-(uint)(DAT_0048c81c != 0) & 0xffffff00) + 0x150,
                   (HGLOBAL)((int)local_950 + 0x3c),0x10,0x10,pbVar8);
      pbVar8 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x19ac0,0,4);
      FUN_0047e09b(local_94c + (-(uint)(DAT_0048c81c != 0) & 0x50) + 0x10,
                   (HGLOBAL)((int)local_950 + 0x1a),0x10,0x40,pbVar8);
      pbVar8 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x19ec0,0,4);
      FUN_0047e09b(local_94c + (-(uint)(DAT_0048c81c != 0) & 0x50) + 0x140,
                   (HGLOBAL)((int)local_950 + 0x1a),0x10,0x40,pbVar8);
    }
    FUN_0041e5f6();
    local_14 = param_1;
    local_1c = 1;
    cVar2 = FUN_0041c330(0x4b0770);
    bVar11 = cVar2 != '\0';
    uVar3 = FUN_0042a910((undefined2 *)&DAT_004b0770);
    if ((uVar3 & 0x800) != 0) {
      cVar2 = '\x03';
    }
    while ((char)*local_14 != '\0') {
      local_92c = (-(uint)(local_28 != 0) & 10) + 0x14;
      if (local_1c == 0) {
        FUN_0041e5db();
        if (local_28 == 0) {
          FUN_00473202(local_94c,local_950,0x150,0x90,0,0);
        }
        else {
          FUN_0041e6a3((int)(local_94c + (-(uint)(DAT_0048c81c != 0) & 0x50) + 0x20),
                       (int)local_950 + 0x1a,0x120,0x40,0,0x12);
        }
        FUN_0041e5f6();
      }
      SendMessageA(DAT_004b6a68,0x202,0,0);
      if (local_28 == 0) {
        FUN_0040ec84(&DAT_00492f38,0xac);
      }
      else {
        FUN_0040ec84(&DAT_00492f38,0x1f);
      }
      local_24 = local_24 & 0xffffff00;
      while (((char)*local_14 != '\0' && ((int)(local_24 & 0xff) < (int)(4 - (uint)bVar10)))) {
        if (local_28 == 0) {
          iVar9 = FUN_0042c8b0((int)(local_94c + 0x18 + ((int)(local_94c + 0x18) >> 0x1f & 7)) >> 3,
                               (int)local_950 + local_92c,local_14,(uint)bVar11);
          local_14 = (ushort *)((int)local_14 + iVar9);
          local_92c = local_92c + 0x1e;
        }
        else {
          iVar9 = FUN_0042c8b0((int)(local_94c + (-(uint)(DAT_0048c81c != 0) & 0x50) + 0x20 +
                                    ((int)(local_94c + (-(uint)(DAT_0048c81c != 0) & 0x50) + 0x20)
                                     >> 0x1f & 7)) >> 3,(int)local_950 + local_92c,local_14,
                               (uint)bVar11);
          local_14 = (ushort *)((int)local_14 + iVar9);
          local_92c = local_92c + 0x14;
        }
        local_24 = CONCAT31(local_24._1_3_,(char)local_24 + '\x01');
      }
      FUN_00426066(0x497fb0);
      SendMessageA(DAT_004b6a68,0x202,0,0);
      switch(cVar2) {
      case '\0':
        FUN_0042c646(0xf);
        break;
      case '\x01':
        FUN_0042c646(10);
        break;
      case '\x02':
        FUN_0042c646(0x14);
        break;
      case '\x03':
        FUN_0042c733();
      }
      local_1c = 0;
    }
    FUN_00426066(0x497fb0);
    FUN_00473623(0x4b6930);
    if (bVar1) {
      FUN_0047e09b(local_954,(HGLOBAL)(local_18 + -0x10),0x18,0x18,local_928);
    }
    local_96c = 1;
  }
  else {
    local_96c = FUN_0042cb6d(param_1,param_2,param_3);
  }
  return local_96c;
}

