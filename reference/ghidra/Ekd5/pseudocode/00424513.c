/* Ghidra pseudocode, not original source. Address: 00424513 */

void __fastcall FUN_00424513(byte *param_1)

{
  byte bVar1;
  char cVar2;
  bool bVar3;
  bool bVar4;
  undefined3 uVar7;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  uint uVar5;
  undefined3 extraout_var_02;
  int iVar6;
  byte bVar8;
  undefined4 extraout_ECX;
  undefined3 extraout_var_03;
  undefined3 uVar9;
  uint extraout_ECX_00;
  undefined4 extraout_EDX;
  uint local_18;
  uint local_14;
  
  bVar8 = 0;
  for (bVar1 = 0; uVar7 = (undefined3)((uint)param_1 >> 8), bVar1 < 0x73; bVar1 = bVar1 + 1) {
    cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
    if (cVar2 == '\x02') {
      bVar3 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      bVar4 = FUN_00406710(*(int *)(param_1 + 8));
      if ((CONCAT31(extraout_var,bVar3) == CONCAT31(extraout_var_00,bVar4)) &&
         (bVar3 = FUN_0042097a(*param_1,CONCAT31((int3)((uint)extraout_ECX >> 8),param_1[0xc])),
         CONCAT31(extraout_var_01,bVar3) != 0)) {
        param_1[bVar8 + 0xd] = bVar1;
        bVar8 = bVar8 + 1;
      }
    }
  }
  bVar1 = 0;
  while (param_1[bVar1 + 0xd] != 0xff) {
    param_1[0xc] = param_1[bVar1 + 0xd];
    uVar5 = FUN_0043c548(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24,*param_1,
                         CONCAT31(uVar7,param_1[1]),0);
    *(uint *)(param_1 + (uint)bVar1 * 4 + 0x84) = -uVar5;
    bVar3 = FUN_0043b4b0(*(void **)(param_1 + 8),(int)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24),
                         '\x02',*param_1);
    if (CONCAT31(extraout_var_02,bVar3) == 0) {
      param_1[bVar1 + 0x255] = 0;
      uVar9 = extraout_var_03;
    }
    else {
      param_1[bVar1 + 0x255] = param_1[0x254];
      uVar9 = uVar7;
    }
    uVar5 = FUN_00420efb(param_1,CONCAT31(uVar9,bVar1));
    if (*(uint *)(param_1 + 0x2d0) < uVar5) {
      local_14 = FUN_00420efb(param_1,CONCAT31((int3)(uVar5 >> 8),bVar1));
    }
    else {
      local_14 = *(uint *)(param_1 + 0x2d0);
    }
    *(uint *)(param_1 + 0x2d0) = local_14;
    uVar5 = FUN_0042128b(param_1);
    if (*(uint *)(param_1 + 0x2d4) < uVar5) {
      local_18 = FUN_0042128b(param_1);
      uVar5 = extraout_ECX_00;
    }
    else {
      uVar5 = *(uint *)(param_1 + 0x2d4);
      local_18 = uVar5;
    }
    *(uint *)(param_1 + 0x2d4) = local_18;
    uVar5 = FUN_004213a3(param_1,CONCAT31((int3)(uVar5 >> 8),bVar1));
    *(uint *)(param_1 + (uint)bVar1 * 4 + 0x2d8) = uVar5;
    bVar1 = bVar1 + 1;
  }
  FUN_004214bf(param_1);
  bVar1 = 0;
  while (param_1[bVar1 + 0xd] != 0xff) {
    if (param_1[bVar1 + 0x255] != 0) {
      iVar6 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1[bVar1 + 0xd] * 0x24));
      FUN_0043f6cd((int *)(&DAT_004b2c50 + (uint)param_1[bVar1 + 0xd] * 0x24),
                   (uint)param_1[bVar1 + 0xd],iVar6 - *(int *)(param_1 + (uint)bVar1 * 4 + 0x84));
      FUN_00420e25(*param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),param_1[bVar1 + 0xd]));
    }
    bVar1 = bVar1 + 1;
  }
  param_1[0x4ac] = 1;
  param_1[0x4ad] = 0;
  param_1[0x4ae] = 0;
  param_1[0x4af] = 0;
  return;
}

