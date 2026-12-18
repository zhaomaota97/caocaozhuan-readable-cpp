/* Ghidra pseudocode, not original source. Address: 0043dde3 */

undefined4 __fastcall FUN_0043dde3(int *param_1)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  bool bVar5;
  BOOL BVar6;
  int iVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint uVar10;
  uint extraout_ECX_02;
  byte bVar11;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  uint local_24;
  undefined1 local_20;
  int local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  undefined2 local_c [2];
  uint local_8;
  
  local_c[0] = *(undefined2 *)((int)param_1 + 6);
  local_8 = (uint)*(byte *)((int)param_1 + 0xf);
  uVar1 = FUN_0041df70(param_1);
  local_18 = CONCAT31(local_18._1_3_,uVar1);
  local_1c = 0;
  local_10 = local_10 & 0xffffff00;
  local_20 = 0;
  FUN_00453e32(&DAT_004b4250);
  BVar6 = IsWindowVisible(DAT_004b7508);
  if (BVar6 != 0) {
    iVar7 = FUN_0045f670(param_1);
    FUN_00479795(iVar7);
  }
  iVar7 = FUN_0043d538(param_1);
  if (iVar7 == 0) {
    return 0;
  }
  FUN_0045f650(&DAT_004b5df0,*param_1);
  FUN_0044a88a(0x4b3d08);
  FUN_0045bba0(&DAT_004b5e98,*(byte *)((int)param_1 + 6),*(undefined1 *)((int)param_1 + 7));
  bVar11 = 0;
  uVar8 = FUN_0043f8be(param_1,extraout_EDX);
  cVar2 = FUN_0043e273(CONCAT31((int3)((uint)uVar8 >> 8),(char)param_1[1]),(char)uVar8,bVar11);
  uVar8 = extraout_EDX_00;
  if (cVar2 != '\0') {
    FUN_0043e440(&DAT_004b5e98,1);
    uVar8 = extraout_EDX_01;
  }
  iVar7 = FUN_00407a09(&DAT_004a1b68 + *param_1 * 0x48,uVar8,'3');
  if (iVar7 != 0) {
    FUN_0045f710(&local_24);
    bVar11 = 0;
    uVar10 = extraout_ECX;
    while ((bVar11 < 4 && (local_1c == 0))) {
      puVar9 = FUN_004359f5((undefined1 *)((int)param_1 + 6),CONCAT31((int3)(uVar10 >> 8),bVar11));
      FUN_004065a0(&local_24,puVar9);
      uVar10 = extraout_ECX_00;
      if (((local_24 & 0xff) != 0xff) &&
         (bVar3 = FUN_00435884((byte *)&local_24), uVar10 = extraout_ECX_01, bVar3 != 0xff)) {
        local_14 = local_14 & 0xffffff00;
        while (uVar10 = local_14 & 0xff, uVar10 < 0x44) {
          uVar10 = FUN_0041df70((int *)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
          uVar10 = FUN_00409580(&DAT_004af4c0 + (local_14 & 0xff) * 0x46,uVar10 & 0xff);
          if ((uVar10 & 0xff) != 0) {
            uVar10 = FUN_0041df70((int *)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
            uVar10 = FUN_00409580(&DAT_004af4c0 + (local_14 & 0xff) * 0x46,uVar10 & 0xff);
            iVar7 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
            bVar4 = FUN_004065d0((int)(&DAT_004a1b68 + iVar7 * 0x48));
            if ((uVar10 & 0xff) <= (uint)bVar4) {
              local_1c = 1;
              uVar10 = extraout_ECX_02;
              break;
            }
          }
          local_14 = CONCAT31(local_14._1_3_,(char)local_14 + '\x01');
        }
      }
      bVar11 = bVar11 + 1;
    }
  }
  local_14 = local_14 & 0xffffff00;
  do {
    if ((0x43 < (local_14 & 0xff)) || (local_1c != 0)) goto LAB_0043e0de;
    uVar10 = FUN_00409580(&DAT_004af4c0 + (local_14 & 0xff) * 0x46,local_18 & 0xff);
    if ((uVar10 & 0xff) != 0) {
      uVar10 = FUN_00409580(&DAT_004af4c0 + (local_14 & 0xff) * 0x46,local_18 & 0xff);
      bVar11 = FUN_004065d0((int)(&DAT_004a1b68 + *param_1 * 0x48));
      if ((uVar10 & 0xff) <= (uint)bVar11) {
        local_1c = 1;
LAB_0043e0de:
        if (local_1c != 0) {
          FUN_00435110(&DAT_004b5e98,1);
        }
        iVar7 = FUN_0040d9ee(0x4b0770);
        if (iVar7 != 0) {
          FUN_0043e460(&DAT_004b5e98,1);
        }
        FUN_00435130(&DAT_004b5e98,1);
        while ((bVar5 = FUN_00425af0(param_1,2), CONCAT31(extraout_var,bVar5) == 0 &&
               ((local_10 & 0xff) != 0xff))) {
          uVar1 = FUN_0045e69a();
          local_10 = CONCAT31(local_10._1_3_,uVar1);
          SendMessageA(DAT_004b6a68,0x202,0,0);
          if ((local_10 & 0xff) != 0xff) {
            switch(local_10 & 0xff) {
            case 1:
              FUN_0043dada(param_1);
              break;
            case 2:
              FUN_0043dc21(param_1);
              break;
            case 3:
              FUN_0043dcdc(param_1);
              break;
            case 4:
              FUN_00442718(param_1,6);
            }
          }
        }
        if ((local_10 & 0xff) == 0xff) {
          FUN_00406690(param_1,4);
          FUN_004350c0(param_1,(undefined1 *)local_c,0,0);
          *(undefined1 *)((int)param_1 + 0xf) = (undefined1)local_8;
          if (*(char *)((int)param_1 + 0xf) == '\x01') {
            FUN_0043fd34(param_1,1);
          }
          else if (*(char *)((int)param_1 + 0xf) == '\x03') {
            FUN_0043fd34(param_1,0);
          }
        }
        FUN_0043fcc9((int)param_1);
        FUN_0044a88a(0x4b3d08);
        if (((local_10 & 0xff) != 0xff) &&
           (bVar5 = FUN_00425af0(param_1,2), CONCAT31(extraout_var_00,bVar5) != 0)) {
          return 1;
        }
        return 0;
      }
    }
    local_14 = CONCAT31(local_14._1_3_,(char)local_14 + '\x01');
  } while( true );
}

