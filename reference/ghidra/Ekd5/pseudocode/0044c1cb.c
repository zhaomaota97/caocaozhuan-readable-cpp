/* Ghidra pseudocode, not original source. Address: 0044c1cb */

void __fastcall FUN_0044c1cb(byte *param_1)

{
  undefined1 *puVar1;
  byte *pbVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048562a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  FUN_0041fb35(local_114,(uint *)s_HEXZMAP_E5_0048bb98);
  puVar1 = (undefined1 *)FUN_0040e090(&DAT_004ae4c8);
  FUN_0041fc89(local_114,(uint)*param_1,puVar1);
  FUN_004192c5(local_114);
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  DAT_004b422c = *pbVar2 / 3;
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004ae4c8,1,0,4);
  DAT_004b422d = *pbVar2 / 3;
  uVar5 = (uint)DAT_004b422c * (uint)DAT_004b422d;
  puVar3 = (undefined4 *)FUN_0047fa40(&DAT_004aeb38,0x640,0,4);
  puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,2,0,4);
  FUN_0047fcfd(puVar4,puVar3,uVar5);
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

