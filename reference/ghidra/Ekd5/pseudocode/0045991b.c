/* Ghidra pseudocode, not original source. Address: 0045991b */

void __thiscall
FUN_0045991b(void *this,uint param_1,byte param_2,int param_3,uint param_4,int param_5)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  undefined2 *puVar5;
  undefined1 *puVar6;
  byte *pbVar7;
  undefined8 uVar8;
  undefined4 uVar9;
  byte local_a3e;
  undefined1 local_a3d;
  byte *local_a38;
  HGLOBAL local_a34;
  undefined1 local_a30;
  uint local_a28;
  byte local_a24 [2304];
  byte *local_124;
  HGLOBAL local_120;
  uint local_11c;
  uint local_118;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004856c4;
  local_10 = ExceptionList;
  local_118 = 0xffff;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  if (param_3 != 0) {
    if (param_4 < 0x200) {
      local_11c = local_11c & 0xffffff00;
      while ((local_11c & 0xff) < 0x73) {
        uVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (local_11c & 0xff) * 0x24));
        if (((uVar3 == param_4) &&
            (cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (local_11c & 0xff) * 0x24)), cVar1 == '\x02'
            )) && (iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (local_11c & 0xff) * 0x24)),
                  iVar4 != 0)) {
          local_118 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (local_11c & 0xff) * 0x24));
          break;
        }
        local_11c = CONCAT31(local_11c._1_3_,(char)local_11c + '\x01');
      }
    }
    else if ((0x3ff < param_4) && (param_4 < 0x404)) {
      if (param_4 == 0x403) {
        local_118 = FUN_004560f0((int)this);
      }
      else {
        local_118 = FUN_0045602b(this);
      }
    }
    if (local_118 != 0xffff) {
      FUN_0045778f(local_118,'\x01',0,0);
      bVar2 = FUN_00477adc((ushort *)(&DAT_004a1b68 + local_118 * 0x48));
      local_11c = CONCAT31(local_11c._1_3_,bVar2);
      puVar5 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      uVar8 = FUN_0044fa7e(CONCAT22((short)((uint)puVar5 >> 0x10),*puVar5));
      local_a38 = (byte *)uVar8;
      local_124 = local_a38;
      local_a34 = (HGLOBAL)((ulonglong)uVar8 >> 0x20);
      local_120 = local_a34;
      FUN_0047e251((int)local_a38,(int)local_a34,0x30,0x30,(char *)local_a24);
      FUN_0041fb35(local_114,(uint *)s_ITEM_E5_0048bbf0);
      puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      FUN_0041fc89(local_114,param_1,puVar6);
      FUN_004192c5(local_114);
      FUN_0047467a(&DAT_004b69b0,0xe,1);
      for (local_a28 = 0; local_a28 < 8; local_a28 = local_a28 + 1) {
        FUN_0041e5db();
        FUN_00451913(local_124,local_120,0x30,0x30,local_a24,4);
        uVar9 = 4;
        pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_00451913(local_124 + 8,(HGLOBAL)((int)local_120 + (7 - local_a28)),0x20,0x20,pbVar7,
                     uVar9);
        FUN_00403340(&DAT_004b1b18,1);
        FUN_0042c4e0();
        FUN_0041e5f6();
      }
      FUN_00403340(&DAT_004b1b18,5);
      FUN_0042c4e0();
    }
  }
  if (param_5 != 0) {
    FUN_0040beb8(param_1);
    FUN_0042f699(2);
  }
  uVar3 = FUN_0040c6ea((uint)(&DAT_004a1140 + param_1 * 0x19));
  if ((uVar3 & 0xff) == 3) {
    FUN_0040da45(&DAT_004b0770,(byte)param_1);
  }
  else {
    iVar4 = FUN_0040c76e((uint)(&DAT_004a1140 + param_1 * 0x19));
    bVar2 = (-(iVar4 != 0) & 6U) + 3;
    local_a30 = 0;
    local_a3e = param_2;
    if (bVar2 <= param_2) {
      local_a30 = 0xff;
      local_a3e = bVar2;
    }
    uVar3 = FUN_0040c6ea((uint)(&DAT_004a1140 + param_1 * 0x19));
    if ((uVar3 & 0xff) == 2) {
      local_a3d = 0xff;
    }
    else {
      local_a3d = local_a30;
    }
    uVar3 = FUN_0040c6ea((uint)(&DAT_004a1140 + param_1 * 0x19));
    if ((uVar3 & 0xff) == 2) {
      local_a3e = 0xff;
    }
    FUN_0040d79c(&DAT_004b0770,(byte)param_1,local_a3e,local_a3d);
  }
  if ((param_3 != 0) && (local_118 != 0xffff)) {
    bVar2 = FUN_00477adc((ushort *)(&DAT_004a1b68 + local_118 * 0x48));
    FUN_0043fcc9((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

