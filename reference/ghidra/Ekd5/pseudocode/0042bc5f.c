/* Ghidra pseudocode, not original source. Address: 0042bc5f */

void FUN_0042bc5f(void)

{
  undefined1 *puVar1;
  byte *pbVar2;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485321;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  FUN_0041e050(3,'\x02');
  FUN_0041e68f();
  FUN_0041e222();
  FUN_0041fb35(local_114,(uint *)s_LOGO_E5_0048baf0);
  puVar1 = (undefined1 *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0041fc89(local_114,0xc,puVar1);
  FUN_004192c5(local_114);
  FUN_0047cae3(0);
  FUN_0047d1f1(4,0x1f,0);
  FUN_0041e5db();
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,0x280,0x1e0,pbVar2);
  FUN_0041e5f6();
  FUN_0041e405();
  FUN_0042c540(1);
  FUN_0041e5c2();
  FUN_0041e68f();
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

