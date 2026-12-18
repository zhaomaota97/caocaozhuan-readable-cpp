/* Ghidra pseudocode, not original source. Address: 0041c762 */

void __thiscall FUN_0041c762(void *this,char param_1)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined2 *puVar6;
  byte *pbVar7;
  char *pcVar8;
  byte *pbVar9;
  byte *pbVar10;
  undefined3 extraout_var;
  undefined2 extraout_var_00;
  undefined4 extraout_ECX;
  undefined2 extraout_var_01;
  undefined4 extraout_EDX;
  undefined2 extraout_var_02;
  undefined8 uVar11;
  byte bVar12;
  int iVar13;
  byte bVar14;
  undefined4 uVar15;
  undefined2 local_138 [2];
  undefined8 local_134;
  undefined8 local_12c;
  uint local_124;
  byte *local_120;
  HGLOBAL local_11c;
  uint local_118;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048523c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  FUN_0041fb35(local_114,(uint *)s_UNIT_SPC_E5_0048bbd0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
  uVar3 = FUN_0043fc48(*(int **)((int)this + 4));
  FUN_0041fc89(local_114,uVar3 & 0xff,puVar2);
  FUN_004192c5(local_114);
  uVar3 = 0x900;
  puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x8d00,0,4);
  FUN_0047fcfd(puVar5,puVar4,uVar3);
  FUN_0041fb35(local_114,(uint *)s_ITEM_E5_0048bbf0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
  FUN_0041fc89(local_114,(uint)*(byte *)this,puVar2);
  FUN_004192c5(local_114);
  uVar3 = 0x400;
  puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x900,0,4);
  puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
  FUN_0047fcfd(puVar5,puVar4,uVar3);
  puVar6 = (undefined2 *)FUN_00403360(*(int *)((int)this + 4));
  uVar11 = FUN_0044fa7e(CONCAT22((short)((uint)puVar6 >> 0x10),*puVar6));
  local_12c._0_4_ = (byte *)uVar11;
  local_120 = (byte *)local_12c;
  local_12c._4_4_ = (HGLOBAL)((ulonglong)uVar11 >> 0x20);
  local_11c = local_12c._4_4_;
  local_12c = uVar11;
  puVar6 = (undefined2 *)FUN_00403360(*(int *)((int)this + 4));
  FUN_0044fa1f((undefined2 *)&local_124,CONCAT22(extraout_var_00,*puVar6));
  FUN_0041e5db();
  FUN_004036f9(local_124 & 0xff,local_124 >> 8 & 0xff);
  puVar4 = (undefined4 *)
           FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)((int)this + 2) * 0x6300 + 0x3600,0,4);
  FUN_0045137c(local_120,local_11c,0x30,0x30,
               CONCAT31((int3)((uint)extraout_EDX >> 8),*(undefined1 *)((int)this + 2)),puVar4);
  uVar15 = 4;
  pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x900,0,4);
  FUN_00451913(local_120 + 8,(HGLOBAL)((int)local_11c + 0x10),0x20,0x20,pbVar7,uVar15);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,5);
  FUN_0042c4e0();
  FUN_0047467a(&DAT_004b69b0,0x29,1);
  FUN_0041e5db();
  FUN_004036f9(local_124 & 0xff,local_124 >> 8 & 0xff);
  puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  FUN_0045137c(local_120,local_11c,0x30,0x30,
               CONCAT31((int3)((uint)extraout_ECX >> 8),*(undefined1 *)((int)this + 2)),puVar4);
  uVar15 = 4;
  pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x900,0,4);
  FUN_00451913(local_120 + 8,local_11c,0x20,0x20,pbVar7,uVar15);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,10);
  FUN_0042c4e0();
  FUN_0041e5db();
  FUN_004036f9(local_124 & 0xff,local_124 >> 8 & 0xff);
  puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  FUN_0045137c(local_120,local_11c,0x30,0x30,
               CONCAT31((int3)((uint)puVar4 >> 8),*(undefined1 *)((int)this + 2)),puVar4);
  FUN_0041e5f6();
  puVar6 = (undefined2 *)FUN_00403360(*(int *)((int)this + 8));
  uVar11 = FUN_0044fa7e(CONCAT22(extraout_var_01,*puVar6));
  local_134._0_4_ = (int)uVar11;
  local_120 = (byte *)(int)local_134;
  local_134._4_4_ = (HGLOBAL)((ulonglong)uVar11 >> 0x20);
  local_11c = local_134._4_4_;
  local_134 = uVar11;
  puVar6 = (undefined2 *)FUN_00403360(*(int *)((int)this + 8));
  puVar6 = FUN_0044fa1f(local_138,CONCAT22(extraout_var_02,*puVar6));
  FUN_004065a0(&local_124,(undefined1 *)puVar6);
  for (local_118 = 0; local_118 < 0x10; local_118 = local_118 + 1) {
    FUN_0041e5db();
    FUN_0043fcc9(*(int *)((int)this + 8));
    pcVar8 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x7200,0,4);
    FUN_0047e251((int)local_120 + 8,(int)local_11c,0x20,0x20,pcVar8);
    bVar14 = 0;
    puVar2 = (undefined1 *)0x0;
    iVar13 = 1;
    bVar12 = (byte)local_118;
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
    pbVar9 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x7200,0,4);
    pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x900,0,4);
    FUN_0042fd5a(0x20,0x20,pbVar10,pbVar9,pbVar7,bVar12,iVar13,puVar2,bVar14);
    uVar15 = 4;
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
    FUN_00451913((byte *)((int)local_120 + 8),local_11c,0x20,0x20,pbVar7,uVar15);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,1);
    FUN_0042c4e0();
  }
  if (param_1 != -1) {
    uVar15 = 0x44c00;
    iVar13 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_004014f8(&DAT_004917b0,(uint *)s_MEFF_E5_0048bbf8,
                 CONCAT31((int3)((uint)iVar13 >> 8),param_1),iVar13,uVar15);
    uVar1 = FUN_00401e3c(&DAT_004917b0);
    if (CONCAT31(extraout_var,uVar1) != 0) {
      FUN_00401e5c(&DAT_004917b0,(void *)0x0);
    }
    FUN_004016ab(&DAT_004917b0);
  }
  *(undefined4 *)((int)this + 0x1c) = 1;
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

