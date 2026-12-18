/* Ghidra pseudocode, not original source. Address: 0044d092 */

uint __fastcall FUN_0044d092(byte *param_1)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 *puVar4;
  byte *pbVar5;
  char *pcVar6;
  uint uVar7;
  undefined2 extraout_var;
  int iVar8;
  int iVar9;
  size_t sVar10;
  uint local_12c;
  int local_128 [65];
  byte local_24;
  byte local_23;
  tagRECT local_20;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485640;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_128);
  local_8 = 0;
  param_1[1] = 0;
  FUN_00449de6(0);
  FUN_0042b81b(0xe);
  FUN_00474619(0x4b69b8);
  FUN_00474652((undefined4 *)&DAT_004b69b0);
  FUN_004746ca(&DAT_004b69b0,4);
  FUN_00479bd9();
  FUN_00449e52(param_1);
  DAT_004b4234 = 0;
  param_1[0x10] = 0;
  param_1[0x500] = 0;
  param_1[0x501] = 0;
  param_1[0x502] = 0;
  param_1[0x503] = 0;
  FUN_0047d340();
  FUN_0041e050(CONCAT22(extraout_var,(ushort)*param_1),'\x01');
  FUN_0041fb35(local_128,(uint *)s_LOGO_E5_0048baf0);
  puVar4 = (undefined1 *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0041fc89(local_128,4,puVar4);
  FUN_004192c5(local_128);
  pbVar5 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x38,0x280,400,pbVar5);
  FUN_0040ed36(&DAT_00492f38,4);
  GetClientRect(DAT_004b6a68,&local_20);
  local_20.top = local_20.top + 0x38;
  iVar9 = 1;
  pcVar6 = FUN_0044f8f0();
  FUN_0041ecf8(local_20.left,local_20.top,local_20.right,local_20.bottom,0x40,2,0x18,pcVar6,iVar9);
  iVar9 = 1;
  pcVar6 = FUN_0044f8f0();
  FUN_0041ecf8(local_20.left,local_20.top,local_20.right,local_20.bottom,0x40,1,0x15,pcVar6,iVar9);
  FUN_0040ec84(&DAT_00492f38,0x12);
  sVar10 = 0;
  iVar8 = 0;
  iVar9 = 1;
  pcVar6 = FUN_0044f8f0();
  FUN_0041e9b4(&local_20.left,0x20,0x40,pcVar6,iVar9,iVar8,sVar10);
  FUN_0041e405();
  if (*param_1 != DAT_0048baec) {
    FUN_0044c2e3(param_1,*param_1);
  }
  FUN_0044c36b();
  FUN_0044c188(param_1);
  FUN_0041e5c2();
  FUN_00451ab5(&DAT_004b4250,0,0x38,0x270,0x180);
  FUN_0047bb9f();
  uVar3 = FUN_0042a910((undefined2 *)&DAT_004b0770);
  if ((uVar3 & 0x4000) != 0) {
    FUN_0047bc6b();
  }
  DAT_004b4230 = 0;
  for (local_12c = 0; local_12c < 0x73; local_12c = local_12c + 1) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + local_12c * 0x24));
    if (cVar1 != '\0') {
      FUN_0043fe2c((int *)(&DAT_004b2c50 + local_12c * 0x24));
    }
  }
  FUN_0041e5db();
  FUN_004759bc(0);
  FUN_0044c38b((undefined2 *)&local_24,1);
  FUN_0045503f(&DAT_004b4250,local_24,local_23);
  FUN_00455719(0x4b4250);
  FUN_00453b13(&DAT_004b4250);
  FUN_0041e5f6();
  FUN_0041e405();
  FUN_0042c557();
  FUN_00474652((undefined4 *)&DAT_004b69b0);
  bVar2 = FUN_0041c2b0(0x4b0770);
  FUN_004745fe(&DAT_004b69b8,(uint)bVar2);
  FUN_00403340(&DAT_004b1b18,5);
  FUN_0042c4e0();
  FUN_0042b81b(0);
  SetActiveWindow(DAT_004b6a68);
  UpdateWindow(DAT_004b6a68);
  local_8 = 0xffffffff;
  uVar7 = FUN_004032d0(local_128);
  ExceptionList = local_10;
  return uVar7 & 0xffffff00;
}

