/* Ghidra pseudocode, not original source. Address: 004817e0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void entry(void)

{
  byte bVar1;
  DWORD DVar2;
  int iVar3;
  HMODULE pHVar4;
  UINT UVar5;
  byte *pbVar6;
  _STARTUPINFOA local_60;
  undefined1 *local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  byte *pbVar7;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_004877a8;
  puStack_10 = &LAB_00482c08;
  local_14 = ExceptionList;
  local_1c = &stack0xffffff88;
  ExceptionList = &local_14;
  DVar2 = GetVersion();
  _DAT_004bcc64 = DVar2 >> 8 & 0xff;
  _DAT_004bcc60 = DVar2 & 0xff;
  _DAT_004bcc5c = _DAT_004bcc60 * 0x100 + _DAT_004bcc64;
  _DAT_004bcc58 = DVar2 >> 0x10;
  iVar3 = FUN_00483bc0();
  if (iVar3 == 0) {
    FUN_004819b0((undefined *)0x1c);
  }
  local_8 = 0;
  FUN_004839c0();
  FUN_004839b0();
  DAT_004bd888 = (byte *)GetCommandLineA();
  DAT_004bcc98 = FUN_00483370();
  if ((DAT_004bcc98 == (LPSTR)0x0) || (DAT_004bd888 == (byte *)0x0)) {
    FUN_00481630(0xffffffff);
  }
  FUN_004830c0();
  FUN_00482fd0();
  FUN_00481600();
  pbVar6 = DAT_004bd888;
  if (*DAT_004bd888 == 0x22) {
    while( true ) {
      pbVar7 = pbVar6;
      pbVar6 = pbVar7 + 1;
      bVar1 = *pbVar6;
      if ((bVar1 == 0x22) || (bVar1 == 0)) break;
      iVar3 = FUN_00482f70((uint)bVar1);
      if (iVar3 != 0) {
        pbVar6 = pbVar7 + 2;
      }
    }
    if (*pbVar6 == 0x22) {
      pbVar6 = pbVar7 + 2;
    }
  }
  else {
    for (; 0x20 < *pbVar6; pbVar6 = pbVar6 + 1) {
    }
  }
  for (; (*pbVar6 != 0 && (*pbVar6 < 0x21)); pbVar6 = pbVar6 + 1) {
  }
  local_60.dwFlags = 0;
  GetStartupInfoA(&local_60);
  iVar3 = 0;
  pHVar4 = GetModuleHandleA((LPCSTR)0x0);
  UVar5 = FUN_004755b4(pHVar4,iVar3);
  FUN_00481630(UVar5);
  ExceptionList = local_14;
  return;
}

