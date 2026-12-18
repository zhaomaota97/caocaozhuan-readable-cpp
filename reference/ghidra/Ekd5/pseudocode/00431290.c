/* Ghidra pseudocode, not original source. Address: 00431290 */

void __cdecl FUN_00431290(byte param_1)

{
  undefined1 *puVar1;
  byte *pbVar2;
  uint local_11c;
  int local_118 [65];
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485395;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_118);
  local_8 = 0;
  FUN_00403320(&local_14);
  local_8 = CONCAT31(local_8._1_3_,1);
  FUN_00474652((undefined4 *)&DAT_004b69b0);
  FUN_00474619(0x4b69b8);
  FUN_004745fe(&DAT_004b69b8,0x10);
  FUN_004326ac();
  FUN_0041e050(0,'\x02');
  FUN_0041e68f();
  FUN_0041e222();
  FUN_0041fb35(local_118,(uint *)s_LOGO_E5_0048baf0);
  puVar1 = (undefined1 *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0041fc89(local_118,4,puVar1);
  FUN_004192c5(local_118);
  FUN_0047cae3(0);
  FUN_0047d1f1(4,0x1f,0);
  FUN_00432385();
  FUN_00403340(&DAT_004b1b18,0x78);
  FUN_0042c4e0();
  for (local_11c = 0; (int)local_11c < 0x18; local_11c = local_11c + 1) {
    if (local_11c == 0x16) {
      FUN_00403340(&DAT_004b1b18,10);
      FUN_0042c4e0();
      FUN_00431504();
      FUN_00431e13(0x16);
      FUN_00403340(&DAT_004b1b18,10);
      FUN_0042c4e0();
      FUN_00432546();
    }
    else {
      FUN_00403340(&DAT_004b1b18,10);
      FUN_0042c4e0();
      FUN_00431504();
      FUN_00431e13(local_11c);
    }
  }
  FUN_00431a3e(param_1);
  FUN_0041e050(1,'\x02');
  FUN_0041fb35(local_118,(uint *)s_LOGO_E5_0048baf0);
  puVar1 = (undefined1 *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0041fc89(local_118,6,puVar1);
  FUN_004192c5(local_118);
  FUN_0041e5db();
  FUN_0047cae3(0);
  FUN_0041e68f();
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x28,0x280,400,pbVar2);
  FUN_0041e5f6();
  FUN_0041e405();
  FUN_00403340(&DAT_004b1b18,100);
  FUN_0042c4e0();
  FUN_0042c646(200);
  FUN_00474619(0x4b69b8);
  local_8 = local_8 & 0xffffff00;
  FUN_00418f49(&local_14);
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

