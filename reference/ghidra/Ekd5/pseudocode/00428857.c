/* Ghidra pseudocode, not original source. Address: 00428857 */

void FUN_00428857(void)

{
  byte bVar1;
  undefined1 *puVar2;
  ushort *puVar3;
  ushort uVar4;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004852d2;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  bVar1 = FUN_0044f9a0(0x4ac63c);
  uVar4 = (ushort)(byte)s_________0123456789__<_>__ABCDEFG_0048b8d0[bVar1];
  if (uVar4 == 0xff) {
    uVar4 = 0x28;
  }
  FUN_0041fb35(local_114,(uint *)s_PMAP_E5_0048bb80);
  puVar2 = (undefined1 *)FUN_0040e090(&DAT_004aeb38);
  FUN_0041fc89(local_114,(uint)(ushort)(uVar4 - 0x28),puVar2);
  FUN_004192c5(local_114);
  puVar3 = (ushort *)FUN_0047fa40(&DAT_004aeb38,0,0,4);
  *puVar3 = uVar4;
  FUN_0040bc37();
  FUN_004276f3();
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

