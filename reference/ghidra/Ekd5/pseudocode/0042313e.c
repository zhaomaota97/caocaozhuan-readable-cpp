/* Ghidra pseudocode, not original source. Address: 0042313e */

void __fastcall FUN_0042313e(byte *param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  byte *pbVar4;
  uint extraout_ECX;
  byte bVar5;
  int iVar6;
  uint local_14;
  uint local_10;
  
  bVar1 = FUN_0045533d(&DAT_004b4250,param_1[1],param_1[0x2c9],'\x02',*param_1);
  param_1[0xc] = bVar1;
  if ((param_1[0xc] != 0xff) &&
     (iVar2 = FUN_00420422(*param_1,param_1[1],param_1[0xc],*(int *)(param_1 + 0x4a8)), iVar2 != 0))
  {
    FUN_00425349(param_1,0);
    bVar1 = 0;
    while (param_1[bVar1 + 0xd] != 0xff) {
      param_1[0xc] = param_1[bVar1 + 0xd];
      iVar6 = 0;
      bVar5 = *param_1;
      iVar2 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24));
      uVar3 = FUN_0043bfaa(*(void **)(param_1 + 8),
                           (int *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24),
                           &DAT_004a1b68 + iVar2 * 0x48,bVar5,iVar6);
      *(uint *)(param_1 + (uint)bVar1 * 4 + 0x84) = uVar3;
      if (*(int *)(param_1 + (uint)bVar1 * 4 + 0x84) == 0) {
        param_1[bVar1 + 0x255] = 0;
        pbVar4 = param_1;
      }
      else {
        pbVar4 = (byte *)(uint)bVar1;
        (param_1 + 0x255)[(int)pbVar4] = param_1[0x254];
      }
      uVar3 = FUN_00420efb(param_1,CONCAT31((int3)((uint)pbVar4 >> 8),bVar1));
      if (*(uint *)(param_1 + 0x2d0) < uVar3) {
        local_10 = FUN_00420efb(param_1,CONCAT31((int3)(uVar3 >> 8),bVar1));
      }
      else {
        local_10 = *(uint *)(param_1 + 0x2d0);
      }
      *(uint *)(param_1 + 0x2d0) = local_10;
      uVar3 = FUN_0042128b(param_1);
      if (*(uint *)(param_1 + 0x2d4) < uVar3) {
        local_14 = FUN_0042128b(param_1);
        uVar3 = extraout_ECX;
      }
      else {
        uVar3 = *(uint *)(param_1 + 0x2d4);
        local_14 = uVar3;
      }
      *(uint *)(param_1 + 0x2d4) = local_14;
      uVar3 = FUN_004213a3(param_1,CONCAT31((int3)(uVar3 >> 8),bVar1));
      *(uint *)(param_1 + (uint)bVar1 * 4 + 0x2d8) = uVar3;
      bVar1 = bVar1 + 1;
    }
    FUN_004214bf(param_1);
    FUN_004224a8(param_1);
    param_1[0x4ac] = 1;
    param_1[0x4ad] = 0;
    param_1[0x4ae] = 0;
    param_1[0x4af] = 0;
  }
  return;
}

