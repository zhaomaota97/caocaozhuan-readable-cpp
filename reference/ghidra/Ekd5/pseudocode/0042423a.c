/* Ghidra pseudocode, not original source. Address: 0042423a */

void __fastcall FUN_0042423a(byte *param_1)

{
  byte bVar1;
  char cVar2;
  bool bVar3;
  bool bVar4;
  byte bVar5;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  uint uVar6;
  int iVar7;
  byte *pbVar8;
  undefined4 extraout_EDX;
  int iVar9;
  uint local_18;
  uint local_14;
  
  bVar5 = 0;
  for (bVar1 = 0; bVar1 < 0x73; bVar1 = bVar1 + 1) {
    cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
    if (cVar2 == '\x02') {
      bVar3 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      bVar4 = FUN_00406710(*(int *)(param_1 + 8));
      if ((CONCAT31(extraout_var,bVar3) != CONCAT31(extraout_var_00,bVar4)) &&
         (bVar3 = FUN_0042097a(*param_1,CONCAT31(extraout_var_00,bVar1)),
         CONCAT31(extraout_var_01,bVar3) != 0)) {
        param_1[bVar5 + 0xd] = bVar1;
        bVar5 = bVar5 + 1;
      }
    }
  }
  if (bVar5 == 0) {
    param_1[0xd] = param_1[1];
    param_1[0xc] = param_1[0xd];
    param_1[0x84] = 0;
    param_1[0x85] = 0;
    param_1[0x86] = 0;
    param_1[0x87] = 0;
    param_1[bVar1 + 0x255] = 0;
    uVar6 = FUN_00420efb(param_1,0);
    if (*(uint *)(param_1 + 0x2d0) < uVar6) {
      local_14 = FUN_00420efb(param_1,0);
    }
    else {
      local_14 = *(uint *)(param_1 + 0x2d0);
    }
    *(uint *)(param_1 + 0x2d0) = local_14;
    FUN_004218d6(param_1);
  }
  else {
    bVar1 = 0;
    while (param_1[bVar1 + 0xd] != 0xff) {
      param_1[0xc] = param_1[bVar1 + 0xd];
      iVar9 = 0;
      bVar5 = *param_1;
      iVar7 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24));
      uVar6 = FUN_0043bfaa(*(void **)(param_1 + 8),
                           (int *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24),
                           &DAT_004a1b68 + iVar7 * 0x48,bVar5,iVar9);
      *(uint *)(param_1 + (uint)bVar1 * 4 + 0x84) = uVar6;
      pbVar8 = (byte *)(uint)bVar1;
      if (*(int *)(param_1 + (int)pbVar8 * 4 + 0x84) == 0) {
        param_1[bVar1 + 0x255] = 0;
        pbVar8 = param_1;
      }
      else {
        param_1[bVar1 + 0x255] = 0x40;
      }
      uVar6 = FUN_00420efb(param_1,CONCAT31((int3)((uint)pbVar8 >> 8),bVar1));
      if (*(uint *)(param_1 + 0x2d0) < uVar6) {
        local_18 = FUN_00420efb(param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),bVar1));
      }
      else {
        local_18 = *(uint *)(param_1 + 0x2d0);
      }
      *(uint *)(param_1 + 0x2d0) = local_18;
      uVar6 = FUN_0042128b(param_1);
      if (*(uint *)(param_1 + 0x2d4) < uVar6) {
        uVar6 = FUN_0042128b(param_1);
      }
      else {
        uVar6 = *(uint *)(param_1 + 0x2d4);
      }
      *(uint *)(param_1 + 0x2d4) = uVar6;
      uVar6 = FUN_004213a3(param_1,CONCAT31((int3)(uVar6 >> 8),bVar1));
      *(uint *)(param_1 + (uint)bVar1 * 4 + 0x2d8) = uVar6;
      bVar1 = bVar1 + 1;
    }
    FUN_004214bf(param_1);
  }
  FUN_004224a8(param_1);
  param_1[0x4ac] = 1;
  param_1[0x4ad] = 0;
  param_1[0x4ae] = 0;
  param_1[0x4af] = 0;
  return;
}

