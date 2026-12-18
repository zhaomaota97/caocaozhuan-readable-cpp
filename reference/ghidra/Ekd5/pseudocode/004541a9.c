/* Ghidra pseudocode, not original source. Address: 004541a9 */

undefined1 * __thiscall FUN_004541a9(void *this,char param_1,byte param_2)

{
  bool bVar1;
  bool bVar2;
  byte bVar3;
  char cVar4;
  bool bVar5;
  bool bVar6;
  undefined1 *puVar7;
  int iVar8;
  undefined3 extraout_var;
  char *pcVar9;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  BOOL BVar10;
  byte local_1d;
  
  if ((DAT_004b4240 & 1) == 0) {
    DAT_004b4240 = DAT_004b4240 | 1;
    FUN_0045f710(&DAT_004b4244);
    FUN_00481100(0x4544ce);
  }
  bVar1 = true;
  FUN_00453e32(this);
  FUN_00453ea8((int)this);
  puVar7 = FUN_00454003(this);
  FUN_004065a0(&DAT_004b4244,puVar7);
  local_1d = FUN_00435884(&DAT_004b4244);
  if (param_1 != '\0') {
    local_1d = 0xff;
  }
  SendMessageA(DAT_004b6a68,0x202,0,0);
  do {
    iVar8 = FUN_0042c56b();
    if ((((iVar8 == 1) && (iVar8 = FUN_0042c56b(), iVar8 == 1)) && (DAT_004b4234 == '\0')) &&
       (DAT_004b4244 != 0xff)) goto LAB_004544ad;
    FUN_0047eac4();
    FUN_00453ea8((int)this);
    iVar8 = FUN_00454709(this);
    if ((iVar8 == 0) &&
       (bVar2 = FUN_0042f7f0((uint *)&DAT_004b1b18), CONCAT31(extraout_var,bVar2) != 0)) {
      FUN_00406730(0x4b3d08);
      FUN_00453b13(this);
      FUN_0042c4cb(4);
    }
    puVar7 = FUN_00454003(this);
    FUN_004065a0(&DAT_004b4244,puVar7);
    bVar3 = FUN_00435884(&DAT_004b4244);
    if (((local_1d != bVar3) && (FUN_00453e32(this), local_1d = bVar3, bVar3 != 0xff)) &&
       (cVar4 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24)), cVar4 == '\x02')) {
      pcVar9 = (char *)FUN_0047fa40(&DAT_004aeb38,
                                    DAT_004b4244 + 0x12c0 + (uint)DAT_004b4245 * (uint)DAT_004b422c,
                                    0,4);
      if (*pcVar9 == -1) {
        FUN_0044049e(&DAT_004b2c50 + (uint)bVar3 * 0x24);
      }
      else {
        if ((param_1 == '\x03') || (param_1 == '\x04')) {
          bVar2 = true;
        }
        else {
          bVar2 = false;
        }
        bVar5 = FUN_00406710((int)(&DAT_004b2c50 + (uint)DAT_004b5dd8 * 0x24));
        bVar6 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
        if (bVar2 == (CONCAT31(extraout_var_00,bVar5) == CONCAT31(extraout_var_01,bVar6))) {
          FUN_004404bd(&DAT_004b2c50 + (uint)bVar3 * 0x24,param_1,DAT_004b5dd8,param_2);
        }
        else {
          FUN_0044049e(&DAT_004b2c50 + (uint)bVar3 * 0x24);
        }
      }
      BVar10 = IsWindowVisible(DAT_004b7508);
      if (BVar10 != 0) {
        iVar8 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
        FUN_00479795(iVar8);
      }
    }
    iVar8 = FUN_0042c56b();
  } while (iVar8 != 2);
  bVar1 = false;
LAB_004544ad:
  FUN_00453e32(this);
  if (!bVar1) {
    DAT_004b4244 = 0xff;
  }
  return &DAT_004b4244;
}

