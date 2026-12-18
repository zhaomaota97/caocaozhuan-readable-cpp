/* Ghidra pseudocode, not original source. Address: 0042c0a2 */

undefined4 FUN_0042c0a2(void)

{
  undefined1 *puVar1;
  byte *pbVar2;
  undefined4 uVar3;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048534d;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  FUN_00418d60(&DAT_004b0770,0);
  FUN_0042c410(&DAT_004b0770,0);
  FUN_00474619(0x4b69b8);
  FUN_00474652((undefined4 *)&DAT_004b69b0);
  FUN_0047467a(&DAT_004b69b0,0x28,1);
  FUN_0041e5c2();
  FUN_0041e68f();
  FUN_0047b4f7();
  FUN_004764b8();
  FUN_0042c600();
  FUN_0041e050(2,'\x02');
  FUN_0041fb35(local_114,(uint *)s_LOGO_E5_0048baf0);
  puVar1 = (undefined1 *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0041fc89(local_114,7,puVar1);
  FUN_004192c5(local_114);
  FUN_0047cae3(0);
  FUN_0041e5db();
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x28,0x280,400,pbVar2);
  while (DAT_00497a70 != '\0') {
    FUN_0041e5f6();
  }
  FUN_0041e405();
  FUN_00403340(&DAT_004b1b18,0x32);
  FUN_0042c4e0();
  uVar3 = FUN_0042f699(1);
  FUN_0041e5c2();
  FUN_0041e68f();
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return uVar3;
}

