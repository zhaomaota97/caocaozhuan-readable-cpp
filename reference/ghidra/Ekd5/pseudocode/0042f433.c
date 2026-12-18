/* Ghidra pseudocode, not original source. Address: 0042f433 */

uint __cdecl FUN_0042f433(byte *param_1)

{
  bool bVar1;
  byte bVar2;
  undefined3 extraout_var;
  int iVar3;
  byte *pbVar4;
  uint uVar5;
  int local_2c;
  int local_28;
  int local_24;
  HGLOBAL local_1c;
  uint local_18;
  int local_14;
  int local_10;
  int local_8;
  
  local_18 = FUN_0047fc5a((char *)param_1);
  local_14 = 0x140;
  local_1c = (HGLOBAL)0xa0;
  bVar1 = FUN_0040b922();
  if (CONCAT31(extraout_var,bVar1) != 0) {
    local_14 = FUN_00455e44(0x4b4250);
    local_14 = local_14 / 2;
    iVar3 = FUN_00455e6b(0x4b4250);
    local_1c = (HGLOBAL)(iVar3 / 2 + -0x30);
  }
  if (local_18 % 2 == 0) {
    local_18 = local_18 >> 1;
  }
  else {
    local_18 = (local_18 >> 1) + 1;
  }
  uVar5 = local_18 % 3;
  if (uVar5 == 0) {
    local_8 = 0x18;
    if (local_18 / 3 + 1 < 3) {
      local_24 = 2;
    }
    else {
      local_24 = local_18 / 3 + 1;
    }
    local_10 = local_24;
  }
  else if (uVar5 == 1) {
    local_8 = 0x10;
    if (local_18 / 3 + 1 < 3) {
      local_28 = 2;
    }
    else {
      local_28 = local_18 / 3 + 1;
    }
    local_10 = local_28;
  }
  else {
    if (uVar5 != 2) {
      return local_18 / 3;
    }
    local_8 = 0x20;
    if (local_18 / 3 + 2 < 3) {
      local_2c = 2;
    }
    else {
      local_2c = local_18 / 3 + 2;
    }
    local_10 = local_2c;
  }
  pbVar4 = (byte *)(local_14 - ((uint)(local_10 * 0x30) >> 1));
  FUN_0042b81b(0);
  FUN_0042c557();
  FUN_00426066(0x497fb0);
  SendMessageA(DAT_004b6a68,0x202,0,0);
  FUN_0041e5db();
  FUN_004735bb(&DAT_004b6930,pbVar4,local_1c,local_10 * 0x30,0x30,0);
  FUN_0040ed36(&DAT_00492f38,4);
  FUN_0040ed0a(&DAT_00492f38,0);
  FUN_0040ec84(&DAT_00492f38,0xac);
  FUN_0040ecbc(&DAT_00492f38,0);
  MoveToXY(&DAT_00492f38,(uint)(pbVar4 + local_8) >> 3,(int)local_1c + 0x10);
  FUN_0040fa1a(&DAT_00492f38,param_1);
  FUN_0041e5f6();
  bVar2 = FUN_0041c330(0x4b0770);
  FUN_0042c646((bVar2 + 1) * 10);
  FUN_00473623(0x4b6930);
  uVar5 = FUN_0042c600();
  return uVar5;
}

