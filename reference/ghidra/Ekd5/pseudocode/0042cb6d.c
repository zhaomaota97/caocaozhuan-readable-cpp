/* Ghidra pseudocode, not original source. Address: 0042cb6d */

undefined4 __cdecl FUN_0042cb6d(ushort *param_1,uint param_2,uint param_3)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined2 *puVar7;
  undefined4 *puVar8;
  byte *pbVar9;
  byte bVar10;
  undefined4 local_27c;
  ushort *local_270;
  char local_26c;
  char cStack_26b;
  byte local_260 [256];
  HGLOBAL local_160;
  int local_15c;
  HGLOBAL local_158;
  byte *local_154;
  undefined1 local_150;
  undefined3 uStack_14f;
  uint local_14c;
  byte *local_148;
  undefined1 local_144;
  undefined3 uStack_143;
  uint local_140;
  uint local_13c;
  uint local_138;
  ushort *local_134;
  uint local_130;
  uint local_12c;
  int local_128;
  int local_124;
  uint local_120;
  int local_11c;
  int local_118;
  uint local_114;
  int local_110;
  byte local_10c [256];
  uint local_c;
  ushort *local_8;
  
  local_14c = CONCAT31(local_14c._1_3_,0xff);
  if (param_2 < 0x200) {
    local_270 = (ushort *)FUN_0040be60(param_2);
  }
  else {
    local_270 = (ushort *)0x0;
  }
  local_134 = local_270;
  iVar4 = FUN_00455e44(0x4b4250);
  local_130 = CONCAT31(local_130._1_3_,(char)(iVar4 / 0x30));
  iVar4 = FUN_00455e6b(0x4b4250);
  _local_144 = CONCAT31(uStack_143,(char)(iVar4 / 0x30));
  uVar5 = (local_130 & 0xff) / 2;
  _local_150 = CONCAT31(uStack_14f,(char)uVar5);
  uVar6 = (iVar4 / 0x30 & 0xffU) / 2;
  local_140 = CONCAT31(local_140._1_3_,(char)uVar6);
  local_118 = uVar5 * 0x30;
  local_124 = uVar6 * 0x30;
  local_15c = 0;
  bVar1 = FUN_00477adc((ushort *)(&DAT_004a1b68 + param_2 * 0x48));
  local_c = CONCAT31(local_c._1_3_,bVar1);
  if ((bVar1 == 0xff) ||
     (cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24)), cVar2 != '\x02')) {
    local_154 = (byte *)(local_118 + -0xd8);
    local_158 = (HGLOBAL)(local_124 + -0x30);
  }
  else {
    local_15c = 1;
    puVar7 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (local_c & 0xff) * 0x24));
    local_26c = (char)*puVar7;
    cStack_26b = (char)((ushort)*puVar7 >> 8);
    iVar4 = FUN_00451a93(0x4b4250);
    bVar1 = local_26c - (char)(iVar4 / 0x30);
    iVar4 = FUN_00451aa4(0x4b4250);
    bVar10 = cStack_26b - (char)(iVar4 / 0x30);
    if ((bVar1 < 2) || ((int)((local_130 & 0xff) - 2) <= (int)(uint)bVar1)) {
      if (bVar1 < 2) {
        local_148 = (byte *)((bVar1 + 1) * 0x30);
        local_154 = (byte *)((int)local_148 + 0x10);
        local_120 = CONCAT31(local_120._1_3_,3);
      }
      else {
        local_154 = (byte *)((uint)bVar1 * 0x30 + -0x1c0);
        local_148 = (byte *)((uint)bVar1 * 0x30 + -0x10);
        local_120 = CONCAT31(local_120._1_3_,1);
      }
      if ((uint)bVar10 < (local_140 & 0xff)) {
        local_158 = (HGLOBAL)((uint)bVar10 * 0x30 + 8);
      }
      else {
        local_158 = (HGLOBAL)((bVar10 + 1) * 0x30 + -0x68);
      }
      local_160 = (HGLOBAL)((uint)bVar10 * 0x30 + 0x10);
    }
    else {
      if ((uint)bVar1 * 0x30 < 200) {
        local_154 = (byte *)((bVar1 - 1) * 0x30 + 8);
      }
      else {
        iVar4 = FUN_00455e44(0x4b4250);
        if ((int)((bVar1 + 1) * 0x30 + 200) < iVar4) {
          local_154 = (byte *)((uint)bVar1 * 0x30 + -0xb8);
        }
        else {
          local_154 = (byte *)(((local_130 & 0xff) - 1) * 0x30 + -0x1b8);
        }
      }
      local_148 = (byte *)((uint)bVar1 * 0x30 + 0x10);
      if ((uint)bVar10 < (local_140 & 0xff)) {
        local_160 = (HGLOBAL)((bVar10 + 1) * 0x30);
        local_158 = (HGLOBAL)((int)local_160 + 0x10);
        local_120 = (uint)local_120._1_3_ << 8;
      }
      else {
        local_158 = (HGLOBAL)((uint)bVar10 * 0x30 + -0x70);
        local_160 = (HGLOBAL)((uint)bVar10 * 0x30 + -0x10);
        local_120 = CONCAT31(local_120._1_3_,2);
      }
    }
  }
  iVar4 = FUN_00451a4f(0x4b4250);
  local_154 = (byte *)((int)local_154 + iVar4);
  iVar4 = FUN_00451a60(0x4b4250);
  local_158 = (HGLOBAL)((int)local_158 + iVar4);
  iVar4 = FUN_00451a4f(0x4b4250);
  local_148 = (byte *)((int)local_148 + iVar4);
  iVar4 = FUN_00451a60(0x4b4250);
  local_160 = (HGLOBAL)((int)local_160 + iVar4);
  local_138 = (uint)((param_3 & 0x10) != 0);
  local_128 = 3;
  FUN_0042c557();
  FUN_0041e5db();
  FUN_0040ed36(&DAT_00492f38,4);
  FUN_0040ecbc(&DAT_00492f38,0);
  if (DAT_004b1b20 != local_134) {
    DAT_0048c818 = (uint)(DAT_0048c818 == 0);
    DAT_004b1b20 = local_134;
  }
  if (param_2 == 0) {
    DAT_0048c818 = 1;
  }
  FUN_0047e251((int)local_148,(int)local_160,0x10,0x10,(char *)local_260);
  FUN_004735bb(&DAT_004b6930,local_154,local_158,0x1b0,0x60,0);
  FUN_0047d1f1(4,0x1f,0);
  if (local_15c != 0) {
    switch(local_120 & 0xff) {
    case 0:
      uVar5 = 0x100;
      pbVar9 = local_10c;
      puVar8 = (undefined4 *)FUN_0047fa40(&DAT_004aeb50,0x197c0,0,4);
      FUN_0047fcfd(puVar8,(undefined4 *)pbVar9,uVar5);
      FUN_0041ed5c((int)local_10c,0x10,0x10);
      break;
    case 1:
      pbVar9 = local_10c;
      iVar4 = FUN_0047fa40(&DAT_004aeb50,0x196c0,0,4);
      FUN_0041ee53(0x10,0x10,iVar4,(int)pbVar9);
      break;
    case 2:
      uVar5 = 0x100;
      pbVar9 = local_10c;
      puVar8 = (undefined4 *)FUN_0047fa40(&DAT_004aeb50,0x197c0,0,4);
      FUN_0047fcfd(puVar8,(undefined4 *)pbVar9,uVar5);
      break;
    case 3:
      uVar5 = 0x100;
      pbVar9 = local_10c;
      puVar8 = (undefined4 *)FUN_0047fa40(&DAT_004aeb50,0x196c0,0,4);
      FUN_0047fcfd(puVar8,(undefined4 *)pbVar9,uVar5);
    }
    FUN_0047e09b(local_148,local_160,0x10,0x10,local_10c);
  }
  uVar5 = FUN_004075a7(local_134);
  FUN_0041e8e1(local_154 + (-(uint)(DAT_0048c818 != 0) & 0xfffffea0) + 0x168,
               (HGLOBAL)((int)local_158 + 8),uVar5);
  FUN_0040ec84(&DAT_00492f38,0x3a);
  MoveToXY(&DAT_00492f38,
           (int)(local_154 + (-(uint)(DAT_0048c818 != 0) & 0x50) + 0x10 +
                ((int)(local_154 + (-(uint)(DAT_0048c818 != 0) & 0x50) + 0x10) >> 0x1f & 7)) >> 3,
           (int)local_158 + 6);
  FUN_00407757((int)local_134);
  FUN_0040faa0();
  FUN_0041e6a3((int)(local_154 + (-(uint)(DAT_0048c818 != 0) & 0x50) + 0x20),(int)local_158 + 0x1a,
               0x120,0x40,0,0x12);
  FUN_0047d1f1(4,0x1f,0);
  pbVar9 = (byte *)FUN_0047fa40(&DAT_004aeb50,(-(uint)(DAT_0048c818 != 0) & 0xffffff00) + 0x199c0,0,
                                4);
  FUN_0047e09b(local_154 + (-(uint)(DAT_0048c818 != 0) & 0xffffff00) + 0x150,
               (HGLOBAL)((int)local_158 + 0x3c),0x10,0x10,pbVar9);
  pbVar9 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x19ac0,0,4);
  FUN_0047e09b(local_154 + (-(uint)(DAT_0048c818 != 0) & 0x50) + 0x10,
               (HGLOBAL)((int)local_158 + 0x1a),0x10,0x40,pbVar9);
  pbVar9 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x19ec0,0,4);
  FUN_0047e09b(local_154 + (-(uint)(DAT_0048c818 != 0) & 0x50) + 0x140,
               (HGLOBAL)((int)local_158 + 0x1a),0x10,0x40,pbVar9);
  FUN_0041e5f6();
  local_8 = param_1;
  local_110 = 1;
  cVar2 = FUN_0041c330(0x4b0770);
  local_12c = CONCAT31(local_12c._1_3_,cVar2);
  local_13c = (uint)(cVar2 != '\0');
  uVar3 = FUN_0042a910((undefined2 *)&DAT_004b0770);
  if ((uVar3 & 0x800) != 0) {
    local_12c = CONCAT31(local_12c._1_3_,3);
  }
  while ((char)*local_8 != '\0') {
    local_11c = 0x1e;
    if (local_110 == 0) {
      FUN_0041e5db();
      FUN_0041e6a3((int)(local_154 + (-(uint)(DAT_0048c818 != 0) & 0x50) + 0x20),
                   (int)local_158 + 0x1a,0x120,0x40,0,0x12);
      FUN_0041e5f6();
    }
    SendMessageA(DAT_004b6a68,0x202,0,0);
    FUN_0040ec84(&DAT_00492f38,0x1f);
    local_114 = local_114 & 0xffffff00;
    while (((char)*local_8 != '\0' && ((int)(local_114 & 0xff) < local_128))) {
      iVar4 = FUN_0042c8b0((int)(local_154 + (-(uint)(DAT_0048c818 != 0) & 0x50) + 0x20 +
                                ((int)(local_154 + (-(uint)(DAT_0048c818 != 0) & 0x50) + 0x20) >>
                                 0x1f & 7)) >> 3,(int)local_158 + local_11c,local_8,local_13c);
      local_8 = (ushort *)((int)local_8 + iVar4);
      local_11c = local_11c + 0x14;
      local_114 = CONCAT31(local_114._1_3_,(char)local_114 + '\x01');
    }
    FUN_00426066(0x497fb0);
    SendMessageA(DAT_004b6a68,0x202,0,0);
    switch(local_12c & 0xff) {
    case 0:
      FUN_0042c646(0xf);
      break;
    case 1:
      FUN_0042c646(10);
      break;
    case 2:
      FUN_0042c646(0x14);
      break;
    case 3:
      FUN_0042c733();
    }
    local_110 = 0;
  }
  FUN_00426066(0x497fb0);
  FUN_00473623(0x4b6930);
  if (local_15c != 0) {
    FUN_0047e09b(local_148,local_160,0x10,0x10,local_260);
  }
  if (((local_14c & 0xff) == 0xff) || ((local_14c & 0xff) == 1)) {
    local_27c = 1;
  }
  else {
    local_27c = 0;
  }
  return local_27c;
}

