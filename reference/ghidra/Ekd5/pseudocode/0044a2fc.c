/* Ghidra pseudocode, not original source. Address: 0044a2fc */

void __fastcall FUN_0044a2fc(int param_1)

{
  byte *pbVar1;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004855e8;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  if (*(int *)(param_1 + 0x14) != 0) {
    FUN_0047eac4();
    FUN_0047cae3(4);
    FUN_0047d1ca(7);
    FUN_0047d1f1(0,0x1f,0);
    pbVar1 = (byte *)FUN_0047fa40(&DAT_004aeb50,(uint)*(byte *)(param_1 + 0x18) * 0x2a30 + 0x1c7e0,0
                                  ,4);
    FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_00486828,DAT_0048682c,pbVar1);
    FUN_0047cae3(0);
    *(byte *)(param_1 + 0x18) = *(char *)(param_1 + 0x18) + 1U & 3;
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

