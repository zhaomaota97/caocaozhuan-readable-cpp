/* Ghidra pseudocode, not original source. Address: 00445c81 */

void FUN_00445c81(int param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  byte *local_128;
  uint local_120;
  int local_118 [65];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485506;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  uVar1 = FUN_0043fc48(*(int **)(param_1 + 4));
  local_14 = CONCAT31(local_14._1_3_,(char)uVar1);
  FUN_004032b0(local_118);
  local_8 = 0;
  FUN_0041fb35(local_118,(uint *)s_UNIT_ATK_E5_0048bbc0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x37800,0,4);
  FUN_0041fc89(local_118,local_14 & 0xff,puVar2);
  FUN_004192c5(local_118);
  iVar3 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  iVar4 = FUN_0047fa40(&DAT_004ae4c8,0x3f800,0,4);
  local_128 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x43800,0,4);
  for (local_120 = 0; local_120 < 4; local_120 = local_120 + 1) {
    if (*(char *)(param_1 + 0xe) == '\x01') {
      FUN_0041ee53(0x40,0x40,iVar4 + local_120 * 0x1000,(int)local_128);
    }
    else {
      local_128 = (byte *)(iVar4 + local_120 * 0x1000);
    }
    FUN_00430a76(local_128,iVar3 + local_120 * 0x4000,0x40,0x40);
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

