/* Ghidra pseudocode, not original source. Address: 0043d108 */

undefined4 __fastcall FUN_0043d108(int param_1)

{
  undefined4 uVar1;
  byte bVar2;
  bool bVar3;
  bool bVar4;
  char cVar5;
  undefined2 *puVar6;
  undefined1 *puVar7;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar8;
  undefined2 extraout_var_01;
  undefined4 *puVar9;
  uint extraout_EDX;
  uint extraout_EDX_00;
  uint extraout_EDX_01;
  uint extraout_EDX_02;
  uint extraout_EDX_03;
  uint extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined8 uVar10;
  byte *local_14c;
  HGLOBAL local_148;
  uint local_13c;
  undefined1 uStack_138;
  undefined1 uStack_137;
  undefined4 *local_134;
  uint local_130;
  uint local_12c;
  byte local_128;
  undefined3 uStack_127;
  undefined4 local_124;
  undefined4 *local_120;
  undefined4 local_11c;
  int local_118 [65];
  int *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004853cc;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  puVar6 = (undefined2 *)FUN_00403360(param_1);
  uStack_138 = (undefined1)*puVar6;
  uStack_137 = (undefined1)((ushort)*puVar6 >> 8);
  FUN_00418cd0(&local_11c,0xff,0xff);
  local_124 = 0;
  FUN_004032b0(local_118);
  local_8 = 0;
  uVar8 = extraout_EDX;
  for (local_12c = 0; uVar1 = local_124, local_12c < 8; local_12c = local_12c + 1) {
    puVar7 = FUN_004359f5(&uStack_138,CONCAT31((int3)(uVar8 >> 8),(undefined1)local_12c));
    FUN_004065a0(&local_11c,puVar7);
    uVar8 = extraout_EDX_00;
    if ((local_11c & 0xff) != 0xff) {
      bVar2 = FUN_00435884((byte *)&local_11c);
      _local_128 = CONCAT31(uStack_127,bVar2);
      uVar8 = extraout_EDX_01;
      if (bVar2 != 0xff) {
        local_14 = (int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24);
        uVar10 = FUN_0043b470(local_14);
        uVar8 = (uint)((ulonglong)uVar10 >> 0x20);
        if (((uint)uVar10 & 0xff) == 0xc) {
          bVar3 = FUN_00406710((int)local_14);
          bVar4 = FUN_00406710(param_1);
          uVar8 = extraout_EDX_02;
          if (CONCAT31(extraout_var,bVar3) == CONCAT31(extraout_var_00,bVar4)) {
            cVar5 = FUN_00418c90((int)local_14);
            uVar8 = extraout_EDX_03;
            if (cVar5 == '\x02') {
              FUN_0041fb35(local_118,(uint *)s_UNIT_SPC_E5_0048bbd0);
              puVar7 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
              FUN_0041c2b0((int)local_14);
              uVar8 = FUN_0043fc48(local_14);
              FUN_0041fc89(local_118,uVar8 & 0xff,puVar7);
              FUN_004192c5(local_118);
              local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
              local_120 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
              FUN_0047fcfd(local_120,local_134,0x900);
              local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x1000,0,4);
              local_120 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x7b00,0,4);
              FUN_0047fcfd(local_120,local_134,0x900);
              local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x2000,0,4);
              local_120 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x7200,0,4);
              FUN_0047fcfd(local_120,local_134,0x900);
              local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x3000,0,4);
              local_120 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x7b00,0,4);
              FUN_0041ee53(0x30,0x30,(int)local_120,(int)local_134);
              FUN_0045503f(&DAT_004b4250,(byte)local_11c,local_11c._1_1_);
              uVar10 = FUN_0044fa7e(CONCAT22(extraout_var_01,(undefined2)local_11c));
              local_14c = (byte *)uVar10;
              local_148 = (HGLOBAL)((ulonglong)uVar10 >> 0x20);
              FUN_0044fa1f((undefined2 *)&local_13c,
                           CONCAT22((short)((ulonglong)uVar10 >> 0x10),(undefined2)local_11c));
              local_130 = 0;
              uVar8 = extraout_EDX_04;
              while (local_130 < 5) {
                FUN_0041e5db();
                FUN_004036f9(local_13c & 0xff,local_13c >> 8 & 0xff);
                puVar9 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,local_130 % 4 << 0xc,0,4);
                FUN_0045137c(local_14c,local_148,0x30,0x30,
                             CONCAT31((int3)((uint)extraout_EDX_05 >> 8),local_128),puVar9);
                FUN_0041e5f6();
                FUN_00403340(&DAT_004b1b18,2);
                FUN_0042c4e0();
                uVar8 = local_130 + 1;
                local_130 = uVar8;
              }
              local_124 = 1;
            }
          }
        }
      }
    }
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return uVar1;
}

