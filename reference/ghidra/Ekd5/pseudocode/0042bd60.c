/* Ghidra pseudocode, not original source. Address: 0042bd60 */

void FUN_0042bd60(void)

{
  char cVar1;
  undefined1 *puVar2;
  byte *pbVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 uVar4;
  uint local_118;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485337;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  FUN_0041e050(0,'\x02');
  FUN_0041e68f();
  FUN_0041e222();
  FUN_0041fb35(local_114,(uint *)s_LOGO_E5_0048baf0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0041fc89(local_114,0,puVar2);
  for (local_118 = 0; local_118 < 3; local_118 = local_118 + 1) {
    puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,local_118 << 0xc,0,4);
    FUN_0041fc89(local_114,local_118 + 1,puVar2);
  }
  FUN_004192c5(local_114);
  FUN_0047cae3(0);
  FUN_0047d1f1(4,0x1f,0);
  FUN_0041e5db();
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x28,0x280,400,pbVar3);
  uVar4 = extraout_ECX;
  for (local_118 = 0; local_118 < 3; local_118 = local_118 + 1) {
    cVar1 = FUN_0041a284(CONCAT31((int3)((uint)uVar4 >> 8),(undefined1)local_118));
    uVar4 = extraout_ECX_00;
    if (cVar1 != '\0') {
      pbVar3 = (byte *)FUN_0047fa40(&DAT_004ae4c8,local_118 << 0xc,0,4);
      FUN_0047e09b((byte *)(local_118 * 100 + 0xbc),(HGLOBAL)0x154,0x40,0x40,pbVar3);
      uVar4 = extraout_ECX_01;
    }
  }
  FUN_0041e5f6();
  FUN_0041e405();
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

