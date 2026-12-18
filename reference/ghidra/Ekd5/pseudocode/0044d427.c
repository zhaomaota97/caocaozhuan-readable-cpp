/* Ghidra pseudocode, not original source. Address: 0044d427 */

void __fastcall FUN_0044d427(byte *param_1)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  BOOL BVar4;
  undefined1 *puVar5;
  byte *pbVar6;
  char *pcVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  undefined2 extraout_var;
  undefined *this;
  int iVar10;
  uint uVar11;
  undefined1 uVar12;
  int iVar13;
  size_t sVar14;
  byte local_12c;
  byte local_12b;
  uint local_128;
  int local_124 [65];
  tagRECT local_20;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485656;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_124);
  local_8 = 0;
  FUN_00449de6(0);
  FUN_0042b81b(0xe);
  FUN_00474619(0x4b69b8);
  FUN_00474652((undefined4 *)&DAT_004b69b0);
  FUN_004746ca(&DAT_004b69b0,4);
  BVar4 = IsWindowVisible(DAT_004b5ff0);
  if (BVar4 != 0) {
    FUN_00460b9e(0x4b6028);
  }
  FUN_00479bd9();
  FUN_0042c410(&DAT_004b0770,*param_1);
  FUN_00449e52(param_1);
  DAT_004b4234 = 0;
  param_1[5] = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[0x10] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[0x4fc] = 0;
  param_1[0x4fd] = 0;
  param_1[0x4fe] = 0;
  param_1[0x4ff] = 0;
  param_1[0x11] = DAT_00496e21;
  param_1[4] = DAT_00496e22;
  bVar1 = FUN_0044f900(0x492f90);
  param_1[3] = bVar1;
  param_1[0x500] = 0;
  param_1[0x501] = 0;
  param_1[0x502] = 0;
  param_1[0x503] = 0;
  DAT_0048bae4 = 0xffff;
  DAT_0048bae0 = 0xffff;
  FUN_0047d340();
  FUN_0041e050(CONCAT22(extraout_var,(ushort)*param_1),'\x01');
  FUN_0041fb35(local_124,(uint *)s_LOGO_E5_0048baf0);
  puVar5 = (undefined1 *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0041fc89(local_124,4,puVar5);
  FUN_004192c5(local_124);
  pbVar6 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x38,0x280,400,pbVar6);
  FUN_0040ed36(&DAT_00492f38,4);
  GetClientRect(DAT_004b6a68,&local_20);
  local_20.top = local_20.top + 0x38;
  iVar13 = 1;
  pcVar7 = FUN_0044f8f0();
  FUN_0041ecf8(local_20.left,local_20.top,local_20.right,local_20.bottom,0x40,2,0x18,pcVar7,iVar13);
  iVar13 = 1;
  pcVar7 = FUN_0044f8f0();
  FUN_0041ecf8(local_20.left,local_20.top,local_20.right,local_20.bottom,0x40,1,0x15,pcVar7,iVar13);
  FUN_0040ec84(&DAT_00492f38,0x12);
  sVar14 = 0;
  iVar10 = 0;
  iVar13 = 1;
  pcVar7 = FUN_0044f8f0();
  FUN_0041e9b4(&local_20.left,0x20,0x40,pcVar7,iVar13,iVar10,sVar14);
  FUN_0041e405();
  FUN_0044c2e3(param_1,*param_1);
  local_128 = local_128 & 0xffffff00;
  while ((local_128 & 0xff) < 0xfa) {
    param_1[(local_128 & 0xff) * 5 + 0x19] = 0xff;
    param_1[(local_128 & 0xff) * 5 + 0x1a] = 0xff;
    param_1[(local_128 & 0xff) * 5 + 0x1b] = 0xff;
    param_1[(local_128 & 0xff) * 5 + 0x1c] = 0xff;
    param_1[(local_128 & 0xff) * 5 + 0x1d] = 0xff;
    local_128 = CONCAT31(local_128._1_3_,(char)local_128 + '\x01');
  }
  FUN_0044c188(param_1);
  FUN_00455fdf((undefined4 *)&DAT_004b5df0);
  uVar12 = 0xff;
  uVar11 = 0x640;
  puVar8 = (undefined4 *)FUN_0047fa40(&DAT_004aeb38,0xc80,0,4);
  FUN_0047fd13(puVar8,uVar11,uVar12);
  local_128 = local_128 & 0xffffff00;
  while ((local_128 & 0xff) < 0x73) {
    FUN_00442613(&DAT_004b2c50 + (local_128 & 0xff) * 0x24,(char)local_128);
    local_128 = CONCAT31(local_128._1_3_,(char)local_128 + '\x01');
  }
  FUN_0044c36b();
  FUN_00403340(&DAT_004b1b18,0x1e);
  FUN_0042c4e0();
  FUN_0041e5c2();
  FUN_00451ab5(&DAT_004b4250,0,0x38,0x270,0x180);
  FUN_0047bb9f();
  uVar3 = FUN_0042a910((undefined2 *)&DAT_004b0770);
  if ((uVar3 & 0x4000) != 0) {
    FUN_0047bc6b();
  }
  DAT_004b4230 = 0;
  FUN_0041e5db();
  FUN_004759bc(0);
  FUN_0044cc85();
  local_128 = local_128 & 0xffffff00;
  while ((local_128 & 0xff) < 0x73) {
    this = &DAT_004b2c50 + (local_128 & 0xff) * 0x24;
    FUN_00406690(this,0x80);
    FUN_00418da0(this,0x1e);
    if ((local_128 & 0xff) < 0x23) {
      cVar2 = FUN_00418c90((int)this);
      if (cVar2 != '\0') {
        uVar11 = FUN_0043fc1a((uint)this);
        if ((uVar11 & 0xff) == 0) {
          FUN_00442669(this,7);
        }
      }
    }
    local_128 = CONCAT31(local_128._1_3_,(char)local_128 + '\x01');
  }
  local_128 = local_128 & 0xffffff00;
  while ((local_128 & 0xff) < 0x73) {
    cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (local_128 & 0xff) * 0x24));
    if (cVar2 != '\0') {
      FUN_0043fe2c((int *)(&DAT_004b2c50 + (local_128 & 0xff) * 0x24));
    }
    local_128 = CONCAT31(local_128._1_3_,(char)local_128 + '\x01');
  }
  FUN_0044c38b((undefined2 *)&local_12c,0);
  FUN_0045503f(&DAT_004b4250,local_12c,local_12b);
  FUN_00455719(0x4b4250);
  FUN_00453b13(&DAT_004b4250);
  FUN_0041e5f6();
  FUN_00474652((undefined4 *)&DAT_004b69b0);
  FUN_0042b81b(0);
  UpdateWindow(DAT_004b6a68);
  FUN_0042c557();
  param_1[0x51c] = 0;
  param_1[0x51d] = 0;
  param_1[0x51e] = 0;
  param_1[0x51f] = 0;
  uVar9 = FUN_00455e44(0x4b4250);
  FUN_00455ea3(&DAT_004b4250,uVar9);
  uVar9 = FUN_00455e6b(0x4b4250);
  FUN_00455eca(&DAT_004b4250,uVar9);
  local_8 = 0xffffffff;
  FUN_004032d0(local_124);
  ExceptionList = local_10;
  return;
}

