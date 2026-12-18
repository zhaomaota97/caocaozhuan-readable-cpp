/* Ghidra pseudocode, not original source. Address: 004446d1 */

void __thiscall FUN_004446d1(void *this,int param_1,int param_2)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  byte *local_12c;
  uint local_124;
  uint local_120;
  int local_118 [65];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004854da;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_118);
  local_8 = 0;
  uVar1 = FUN_0043fc48(*(int **)(param_1 + 4));
  local_14 = CONCAT31(local_14._1_3_,(char)uVar1);
  FUN_0041fb35(local_118,(uint *)s_UNIT_ATK_E5_0048bbc0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x37800,0,4);
  FUN_0041fc89(local_118,local_14 & 0xff,puVar2);
  FUN_004192c5(local_118);
  iVar3 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  iVar4 = FUN_0047fa40(&DAT_004ae4c8,0x3f800,0,4);
  local_12c = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x43800,0,4);
  for (local_120 = 0; local_120 < 4; local_120 = local_120 + 1) {
    if (*(char *)(param_1 + 0xe) == '\x01') {
      FUN_0041ee53(0x40,0x40,iVar4 + local_120 * 0x1000,(int)local_12c);
    }
    else {
      local_12c = (byte *)(iVar4 + local_120 * 0x1000);
    }
    FUN_00430a76(local_12c,iVar3 + local_120 * 0x4000,0x40,0x40);
  }
  for (local_124 = 0; local_124 < 2; local_124 = local_124 + 1) {
    FUN_0047467a(&DAT_004b69b0,7,1);
    for (local_120 = 0; local_120 < 4; local_120 = local_120 + 1) {
      FUN_0041e5db();
      FUN_00443aed(this,param_2,1);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,
                   (byte *)(iVar3 + local_120 * 0x4000),param_1);
      FUN_0041e5f6();
      FUN_00403340(&DAT_004b1b18,2);
      FUN_0042c4e0();
    }
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

