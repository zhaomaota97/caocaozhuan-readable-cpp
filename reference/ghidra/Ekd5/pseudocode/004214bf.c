/* Ghidra pseudocode, not original source. Address: 004214bf */

void __fastcall FUN_004214bf(byte *param_1)

{
  char cVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined2 *puVar4;
  byte bVar5;
  undefined4 extraout_EDX;
  undefined8 uVar6;
  undefined4 uVar7;
  int local_2c;
  int local_20;
  int local_1c;
  int local_10;
  int local_c;
  int local_8;
  
  bVar5 = (&DAT_004866c0)[*param_1];
  if (*param_1 != 0x40) {
    FUN_004218d6(param_1);
  }
  puVar2 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1[0xd] * 0x24));
  FUN_004065a0(param_1 + 0x2cb,puVar2);
  if (*(int *)(param_1 + 0x4b0) != 0) {
    if ((*param_1 == 0x42) || (*param_1 == 0x43)) {
      local_10 = FUN_00455e44(0x4b4250);
      local_10 = local_10 / 2;
      iVar3 = FUN_00455e6b(0x4b4250);
      local_c = iVar3 / 2 + 0x38;
    }
    else {
      FUN_0045503f(&DAT_004b4250,param_1[0x2cb],param_1[0x2cc]);
      puVar4 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1[0xd] * 0x24));
      uVar6 = FUN_0044fa7e(CONCAT22((short)((uint)puVar4 >> 0x10),*puVar4));
      local_20 = (int)uVar6;
      local_1c = (int)((ulonglong)uVar6 >> 0x20);
      local_10 = local_20 + 0x18;
      local_c = local_1c + 0x18;
    }
    FUN_00421879(local_10,local_c);
    param_1[0x4b0] = 0;
    param_1[0x4b1] = 0;
    param_1[0x4b2] = 0;
    param_1[0x4b3] = 0;
  }
  if ((99 < bVar5) && (bVar5 != 0xff)) {
    switch(*param_1) {
    case 3:
      bVar5 = 1;
      break;
    case 8:
      bVar5 = 3;
      break;
    case 0xd:
      bVar5 = 5;
      break;
    case 0x12:
      bVar5 = 7;
      break;
    case 0x26:
      FUN_00421ce5(param_1);
      bVar5 = 0xff;
      break;
    case 0x40:
      bVar5 = 0x16;
      break;
    case 0x41:
      bVar5 = 0x39;
      break;
    case 0x42:
      bVar5 = 0xff;
      break;
    case 0x43:
      bVar5 = 10;
    }
  }
  if (bVar5 != 0xff) {
    FUN_0045503f(&DAT_004b4250,param_1[0x2cb],param_1[0x2cc]);
    uVar7 = 0x44c00;
    iVar3 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_004014f8(&DAT_004917b0,(uint *)s_MEFF_E5_0048bbf8,
                 CONCAT31((int3)((uint)extraout_EDX >> 8),bVar5),iVar3,uVar7);
    cVar1 = FUN_00401c88(&DAT_004917b0,0x74,(int)(param_1 + 0xd));
    if (cVar1 != '\0') {
      FUN_00401e5c(&DAT_004917b0,param_1);
    }
    FUN_004016ab(&DAT_004917b0);
  }
  FUN_0041e5db();
  local_8 = 5;
  bVar5 = 0;
  while ((bVar5 < 0x74 && (param_1[bVar5 + 0xd] != 0xff))) {
    FUN_0043fcc9((int)(&DAT_004b2c50 + (uint)param_1[bVar5 + 0xd] * 0x24));
    local_8 = local_8 + 5;
    bVar5 = bVar5 + 1;
  }
  if (local_8 < 0x14) {
    local_2c = local_8;
  }
  else {
    local_2c = 0x14;
  }
  FUN_00403340(&DAT_004b1b18,local_2c);
  FUN_0042c4e0();
  FUN_0041e5f6();
  return;
}

