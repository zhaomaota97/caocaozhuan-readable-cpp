/* Ghidra pseudocode, not original source. Address: 004218d6 */

void __fastcall FUN_004218d6(byte *param_1)

{
  undefined2 uVar1;
  byte bVar2;
  undefined1 *puVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined2 *puVar7;
  char *pcVar8;
  undefined4 *puVar9;
  byte *pbVar10;
  undefined4 extraout_ECX;
  undefined2 extraout_var;
  undefined8 uVar11;
  undefined4 uVar12;
  int local_13c;
  int local_138;
  int local_130 [65];
  uint local_2c;
  uint local_28;
  uint local_24;
  byte *local_20;
  HGLOBAL local_1c;
  uint local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048528c;
  local_10 = ExceptionList;
  local_2c = 0x1000;
  ExceptionList = &local_10;
  FUN_004032b0(local_130);
  local_8 = 0;
  FUN_0041fb35(local_130,(uint *)s_UNIT_ATK_E5_0048bbc0);
  puVar3 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,local_2c,0,4);
  uVar4 = FUN_0043fc48((int *)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
  FUN_0041fc89(local_130,uVar4 & 0xff,puVar3);
  FUN_004192c5(local_130);
  FUN_00403340(&DAT_004b1b18,8);
  FUN_0047467a(&DAT_004b69b0,8,1);
  if ((param_1[0x254] & 0xc0) != 0xc0) {
    puVar3 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1[0xd] * 0x24));
    FUN_004065a0(param_1 + 0x2cb,puVar3);
    FUN_0045503f(&DAT_004b4250,param_1[0x2cb],param_1[0x2cc]);
  }
  FUN_0041e5db();
  FUN_0045461c(&DAT_004b4250);
  if ((*param_1 == 0x43) || (*param_1 == 0x42)) {
    FUN_00406670(&DAT_004b2c50 + (uint)param_1[1] * 0x24,2);
  }
  else {
    FUN_00435829(param_1[1],param_1[0xd]);
  }
  FUN_0043fcc9((int)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
  bVar2 = FUN_0043e320((int)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
  local_28 = (uint)bVar2;
  switch(local_28) {
  case 0:
    local_2c = local_2c + 0x4000;
    break;
  case 1:
    uVar4 = local_2c + 0x9000;
    local_2c = local_2c + 0x8000;
    iVar5 = FUN_0047fa40(&DAT_004ae4c8,uVar4,0,4);
    iVar6 = FUN_0047fa40(&DAT_004ae4c8,local_2c,0,4);
    FUN_0041ee53(0x40,0x40,iVar6,iVar5);
    local_2c = local_2c + 0x1000;
    break;
  case 2:
    break;
  case 3:
    local_2c = local_2c + 0x8000;
  }
  puVar7 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
  uVar1 = *puVar7;
  FUN_0044fa1f((undefined2 *)&local_24,CONCAT22((short)((uint)puVar7 >> 0x10),uVar1));
  uVar11 = FUN_0044fa7e(CONCAT22(extraout_var,uVar1));
  local_13c = (int)uVar11;
  local_138 = (int)((ulonglong)uVar11 >> 0x20);
  local_20 = (byte *)(local_13c + -8);
  local_1c = (HGLOBAL)(local_138 + -8);
  pcVar8 = (char *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  FUN_004519e6((int)local_20,(int)local_1c,0x40,0x40,pcVar8);
  FUN_004036f9(local_24 & 0xff,local_24 >> 8 & 0xff);
  puVar9 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,local_2c,0,4);
  FUN_0045137c(local_20,local_1c,0x40,0x40,CONCAT31((int3)((uint)extraout_ECX >> 8),param_1[1]),
               puVar9);
  FUN_0041e5f6();
  FUN_0042c4e0();
  local_18 = FUN_0047eb97();
  FUN_0047467a(&DAT_004b69b0,0x27,1);
  FUN_0045f710(&DAT_004af4c0 + (uint)*param_1 * 0x46);
  FUN_0042f699(2);
  uVar4 = FUN_0047eb97();
  local_14 = 0x14 - (uVar4 - local_18);
  if (0 < local_14) {
    FUN_00403340(&DAT_004b1b18,local_14);
  }
  FUN_0042c4e0();
  uVar12 = 0;
  pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  FUN_00451913(local_20,local_1c,0x40,0x40,pbVar10,uVar12);
  local_8 = 0xffffffff;
  FUN_004032d0(local_130);
  ExceptionList = local_10;
  return;
}

