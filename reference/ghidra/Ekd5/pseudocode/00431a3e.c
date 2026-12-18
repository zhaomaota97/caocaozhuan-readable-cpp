/* Ghidra pseudocode, not original source. Address: 00431a3e */

void __cdecl FUN_00431a3e(byte param_1)

{
  undefined1 *puVar1;
  int iVar2;
  byte *pbVar3;
  int local_14c;
  undefined4 local_148;
  int local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined2 local_130;
  undefined4 local_12c;
  undefined2 local_128;
  undefined1 local_126;
  int local_124 [65];
  int local_20;
  undefined4 local_1c;
  int local_18;
  undefined4 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004853ab;
  local_10 = ExceptionList;
  local_12c = DAT_0048c838;
  local_128 = DAT_0048c83c;
  local_126 = DAT_0048c83e;
  local_13c = DAT_0048c840;
  local_138 = DAT_0048c844;
  local_134 = DAT_0048c848;
  local_130 = DAT_0048c84c;
  ExceptionList = &local_10;
  FUN_004032b0(local_124);
  local_8 = 0;
  FUN_00403340(&DAT_004b1b18,10);
  FUN_0042c4e0();
  if (param_1 < 3) {
    FUN_0041fb35(local_124,(uint *)s_LOGO_E5_0048baf0);
    puVar1 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
    FUN_0041fc89(local_124,param_1 + 1,puVar1);
    FUN_004192c5(local_124);
  }
  FUN_0041e5c2();
  FUN_0041e5db();
  FUN_0041e68f();
  iVar2 = FUN_0047fc5a((char *)&local_12c);
  local_20 = 0x40;
  local_18 = iVar2 * 0x10 + 0x40;
  local_1c = 0xa0;
  local_14 = 0xc0;
  local_148 = 0x9f;
  local_140 = 0xbf;
  local_14c = 0x3f;
  local_144 = iVar2 * 0x10 + 0x3f;
  FUN_0047d239(4,0x15,0);
  FUN_0041e9b4(&local_14c,0x10,0x20,(char *)&local_12c,0,1,0);
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(&local_20,0x10,0x20,(char *)&local_12c,0,1,0);
  iVar2 = FUN_0047fc5a((char *)&local_13c);
  local_20 = 0x80;
  local_144 = iVar2 * 0x20 + 0x80;
  local_1c = 0xd0;
  local_14 = 0x110;
  local_14c = 0x80;
  local_148 = 0xd1;
  local_140 = 0x111;
  local_18 = local_144;
  FUN_0047d239(4,0x18,0);
  FUN_0041e9b4(&local_14c,0x20,0x40,(char *)&local_13c,0,1,0);
  local_148 = local_1c;
  local_140 = local_14;
  local_14c = local_20 + -1;
  local_144 = local_18 + -1;
  FUN_0047d239(4,0x15,0);
  FUN_0041e9b4(&local_14c,0x20,0x40,(char *)&local_13c,0,1,0);
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(&local_20,0x20,0x40,(char *)&local_13c,0,1,0);
  if (param_1 < 3) {
    pbVar3 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
    FUN_0047e09b((byte *)0x120,(HGLOBAL)0x154,0x40,0x40,pbVar3);
  }
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,10);
  FUN_0042c4e0();
  FUN_0041e405();
  FUN_00403340(&DAT_004b1b18,0xa0);
  FUN_0042c4e0();
  FUN_0041e5c2();
  FUN_00403340(&DAT_004b1b18,10);
  FUN_0042c4e0();
  local_8 = 0xffffffff;
  FUN_004032d0(local_124);
  ExceptionList = local_10;
  return;
}

