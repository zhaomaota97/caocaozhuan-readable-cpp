/* Ghidra pseudocode, not original source. Address: 0042378d */

void __fastcall FUN_0042378d(byte *param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  undefined4 extraout_EDX;
  uint local_10;
  
  bVar1 = FUN_0045533d(&DAT_004b4250,param_1[1],param_1[0x2c9],'\x03',*param_1);
  param_1[0xc] = bVar1;
  if ((param_1[0xc] != 0xff) &&
     (iVar2 = FUN_00420422(*param_1,param_1[1],param_1[0xc],*(int *)(param_1 + 0x4a8)), iVar2 != 0))
  {
    FUN_00425349(param_1,1);
    bVar1 = 0;
    while (param_1[bVar1 + 0xd] != 0xff) {
      param_1[0xc] = param_1[bVar1 + 0xd];
      uVar3 = FUN_0043c548(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24,*param_1,
                           CONCAT31((int3)((uint)param_1 >> 8),param_1[1]),0);
      *(uint *)(param_1 + (uint)bVar1 * 4 + 0x84) = -uVar3;
      param_1[bVar1 + 0x255] = param_1[0x254];
      uVar3 = FUN_00420efb(param_1,(uint)bVar1);
      if (*(uint *)(param_1 + 0x2d0) < uVar3) {
        local_10 = FUN_00420efb(param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),bVar1));
      }
      else {
        local_10 = *(uint *)(param_1 + 0x2d0);
      }
      *(uint *)(param_1 + 0x2d0) = local_10;
      uVar3 = FUN_0042128b(param_1);
      if (*(uint *)(param_1 + 0x2d4) < uVar3) {
        uVar3 = FUN_0042128b(param_1);
      }
      else {
        uVar3 = *(uint *)(param_1 + 0x2d4);
      }
      *(uint *)(param_1 + 0x2d4) = uVar3;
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

