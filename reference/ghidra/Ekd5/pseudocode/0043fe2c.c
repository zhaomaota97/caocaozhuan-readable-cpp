/* Ghidra pseudocode, not original source. Address: 0043fe2c */

void __fastcall FUN_0043fe2c(int *param_1)

{
  byte bVar1;
  bool bVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined3 extraout_var;
  uint uVar7;
  int local_118 [65];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048543c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_118);
  local_8 = 0;
  bVar1 = *(byte *)(param_1 + 1);
  uVar3 = FUN_0043fc48(param_1);
  local_14 = CONCAT31(local_14._1_3_,(char)uVar3);
  FUN_0041fb35(local_118,(uint *)s_UNIT_MOV_E5_0048bbe0);
  puVar4 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  FUN_0041fc89(local_118,local_14 & 0xff,puVar4);
  FUN_004192c5(local_118);
  uVar7 = 0x6300;
  puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004aab80,(uint)bVar1 * 0x6300,0,4);
  puVar6 = (undefined4 *)FUN_0040e090(&DAT_004ae4c8);
  FUN_0047fcfd(puVar6,puVar5,uVar7);
  bVar2 = FUN_00425af0(param_1,8);
  FUN_00406690(param_1,8);
  FUN_0043fd34(param_1,CONCAT31(extraout_var,bVar2));
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

