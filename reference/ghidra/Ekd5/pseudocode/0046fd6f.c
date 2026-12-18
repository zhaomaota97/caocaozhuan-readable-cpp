/* Ghidra pseudocode, not original source. Address: 0046fd6f */

void __fastcall FUN_0046fd6f(int param_1)

{
  char cVar1;
  int local_118 [65];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004859a6;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_118);
  local_8 = 0;
  cVar1 = FUN_00425b50((int)(&DAT_004af4c0 + (uint)*(byte *)(param_1 + 0x2024) * 0x46));
  local_14 = CONCAT31(local_14._1_3_,cVar1);
  if (cVar1 == -1) {
    local_14 = CONCAT31(local_14._1_3_,1);
  }
  FUN_0041fb35(local_118,(uint *)s_EFFAREA_E5_0048bb50);
  FUN_0041fc89(local_118,local_14 & 0xff,(undefined1 *)(param_1 + 0x1024));
  FUN_004192c5(local_118);
  ShowWindow(DAT_004b5ffc,0);
  FUN_0047cae3(0xc);
  FUN_0047d1ca(7);
  FUN_0047d1f1(0,0,0);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_004868a8,DAT_004868ac,(byte *)(param_1 + 0x1024));
  FUN_0047cae3(0);
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

