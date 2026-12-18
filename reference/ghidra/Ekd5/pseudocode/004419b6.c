/* Ghidra pseudocode, not original source. Address: 004419b6 */

void __thiscall FUN_004419b6(void *this,char param_1)

{
  byte bVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte *pbVar5;
  char *pcVar6;
  byte *pbVar7;
  byte *pbVar8;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined8 uVar9;
  int iVar10;
  int iVar11;
  undefined1 *puVar12;
  byte bVar13;
  uint uVar14;
  byte *local_134;
  HGLOBAL local_130;
  uint local_12c;
  byte *local_128;
  HGLOBAL local_124;
  uint local_120;
  uint local_11c;
  int local_118 [65];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485452;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  uVar9 = FUN_0044fa7e(CONCAT22((short)((uint)this >> 0x10),*(undefined2 *)((int)this + 6)));
  local_134 = (byte *)uVar9;
  local_128 = local_134;
  local_130 = (HGLOBAL)((ulonglong)uVar9 >> 0x20);
  local_124 = local_130;
  FUN_0044fa1f((undefined2 *)&local_12c,
               CONCAT22((short)((ulonglong)uVar9 >> 0x10),*(undefined2 *)((int)this + 6)));
  uVar2 = FUN_0043fc48(this);
  local_14 = CONCAT31(local_14._1_3_,(char)uVar2);
  FUN_004032b0(local_118);
  local_8 = 0;
  if (param_1 == '\0') {
    local_11c = local_11c & 0xffffff00;
    while ((local_11c & 0xff) < 2) {
      FUN_00442ae4((int)this);
      FUN_0043fcc9((int)this);
      FUN_00403340(&DAT_004b1b18,3);
      FUN_0042c4e0();
      FUN_00442abb((int)this);
      FUN_0043fcc9((int)this);
      FUN_00403340(&DAT_004b1b18,3);
      FUN_0042c4e0();
      local_11c = CONCAT31(local_11c._1_3_,(char)local_11c + '\x01');
    }
  }
  else if (param_1 == '\x01') {
    FUN_0041fb35(local_118,(uint *)s_UNIT_SPC_E5_0048bbd0);
    puVar12 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
    FUN_0041fc89(local_118,local_14 & 0xff,puVar12);
    FUN_004192c5(local_118);
    FUN_0047467a(&DAT_004b69b0,6,1);
    FUN_0041e5db();
    FUN_004036f9(local_12c & 0xff,local_12c >> 8 & 0xff);
    puVar3 = (undefined4 *)
             FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)((int)this + 4) * 0x6300 + 0x3600,0,4);
    FUN_0045137c(local_128,local_124,0x30,0x30,
                 CONCAT31((int3)((uint)puVar3 >> 8),*(undefined1 *)((int)this + 4)),puVar3);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,4);
    FUN_0042c4e0();
    FUN_0047467a(&DAT_004b69b0,0x11,1);
    local_11c = local_11c & 0xffffff00;
    while ((local_11c & 0xff) < 0xc) {
      FUN_0041e5db();
      FUN_004036f9(local_12c & 0xff,local_12c >> 8 & 0xff);
      puVar3 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      FUN_0045137c(local_128,local_124,0x30,(local_11c & 0xff) * -4 + 0x30,
                   CONCAT31((int3)((uint)extraout_EDX >> 8),*(undefined1 *)((int)this + 4)),puVar3);
      FUN_0041e5f6();
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
      local_11c = CONCAT31(local_11c._1_3_,(char)local_11c + '\x01');
    }
  }
  else if (param_1 == '\x02') {
    uVar14 = 0x900;
    puVar3 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
    puVar4 = (undefined4 *)
             FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)((int)this + 4) * 0x6300 + 0x5100,0,4);
    FUN_0047fcfd(puVar4,puVar3,uVar14);
    FUN_00442718(this,0x20);
    local_120 = CONCAT31(local_120._1_3_,1);
    while ((local_120 & 0xff) < 3) {
      local_11c = local_11c & 0xffffff00;
      while ((local_11c & 0xff) < (local_120 & 0xff) * 2 + 2) {
        FUN_00442ae4((int)this);
        FUN_0043fcc9((int)this);
        FUN_00403340(&DAT_004b1b18,(local_120 & 0xff) * -2 + 5);
        FUN_0042c4e0();
        FUN_00442abb((int)this);
        FUN_0043fcc9((int)this);
        FUN_00403340(&DAT_004b1b18,(local_120 & 0xff) * -2 + 5);
        FUN_0042c4e0();
        local_11c = CONCAT31(local_11c._1_3_,(char)local_11c + '\x01');
      }
      local_120 = CONCAT31(local_120._1_3_,(char)local_120 + '\x01');
    }
    FUN_00406690(this,0x20);
    FUN_0047467a(&DAT_004b69b0,0x16,1);
    local_11c = local_11c & 0xffffff00;
    while ((local_11c & 0xff) < 0x10) {
      FUN_0041e5db();
      FUN_004036f9(local_12c & 0xff,local_12c >> 8 & 0xff);
      bVar1 = (char)((local_11c & 0xff) / 2) + 1;
      iVar11 = 0x30;
      iVar10 = 0x30;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      FUN_004303c0(pbVar5,iVar10,iVar11,bVar1);
      puVar3 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      FUN_0045137c(local_128,local_124,0x30,0x30,
                   CONCAT31((int3)((uint)puVar3 >> 8),*(undefined1 *)((int)this + 4)),puVar3);
      FUN_0041e5f6();
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
      local_11c = CONCAT31(local_11c._1_3_,(char)local_11c + '\x01');
    }
    local_11c = local_11c & 0xffffff00;
    while ((local_11c & 0xff) < 0x10) {
      FUN_0041e5db();
      FUN_004036f9(local_12c & 0xff,local_12c >> 8 & 0xff);
      pcVar6 = (char *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_0047e251((int)local_128,(int)local_124,0x30,0x30,pcVar6);
      bVar13 = 0;
      puVar12 = (undefined1 *)0x0;
      iVar10 = 1;
      bVar1 = (byte)local_11c;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x900,0,4);
      pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      pbVar8 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      FUN_0042fd5a(0x30,0x30,pbVar8,pbVar7,pbVar5,bVar1,iVar10,puVar12,bVar13);
      puVar3 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x900,0,4);
      FUN_0045137c(local_128,local_124,0x30,0x30,
                   CONCAT31((int3)((uint)extraout_EDX_00 >> 8),*(undefined1 *)((int)this + 4)),
                   puVar3);
      FUN_0041e5f6();
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
      local_11c = CONCAT31(local_11c._1_3_,(char)local_11c + '\x01');
    }
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

