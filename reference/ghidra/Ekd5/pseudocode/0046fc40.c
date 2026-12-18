/* Ghidra pseudocode, not original source. Address: 0046fc40 */

void __fastcall FUN_0046fc40(int param_1)

{
  byte bVar1;
  uint local_118;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485990;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  bVar1 = FUN_00418c90((int)(&DAT_004af4c0 + (uint)*(byte *)(param_1 + 0x2024) * 0x46));
  local_118 = (uint)bVar1;
  if (bVar1 == 0xff) {
    local_118 = 0x10;
  }
  FUN_0041fb35(local_114,(uint *)s_HITAREA_E5_0048bb40);
  FUN_0041fc89(local_114,local_118,(undefined1 *)(param_1 + 0x24));
  FUN_004192c5(local_114);
  ShowWindow(DAT_004b5ff8,0);
  FUN_0047cae3(0xb);
  FUN_0047d1ca(7);
  FUN_0047d1f1(0,0,0);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_00486898,DAT_0048689c,(byte *)(param_1 + 0x24));
  FUN_0047cae3(0);
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

