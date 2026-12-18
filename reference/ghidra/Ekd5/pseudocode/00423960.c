/* Ghidra pseudocode, not original source. Address: 00423960 */

void __fastcall FUN_00423960(byte *param_1)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  undefined3 extraout_var;
  uint uVar4;
  byte *extraout_EDX;
  byte *pbVar5;
  undefined4 extraout_EDX_00;
  uint local_10;
  
  bVar1 = FUN_0045533d(&DAT_004b4250,param_1[1],param_1[0x2c9],'\x03',*param_1);
  param_1[0xc] = bVar1;
  if ((param_1[0xc] != 0xff) &&
     (iVar3 = FUN_00420422(*param_1,param_1[1],param_1[0xc],*(int *)(param_1 + 0x4a8)), iVar3 != 0))
  {
    FUN_00425349(param_1,1);
    bVar1 = 0;
    while (param_1[bVar1 + 0xd] != 0xff) {
      param_1[0xc] = param_1[bVar1 + 0xd];
      bVar2 = FUN_0043b4b0(*(void **)(param_1 + 8),(int)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24),
                           '\x02',*param_1);
      if (CONCAT31(extraout_var,bVar2) == 0) {
        param_1[bVar1 + 0x255] = 0;
        pbVar5 = extraout_EDX;
      }
      else {
        param_1[bVar1 + 0x255] = 0xb8;
        pbVar5 = param_1;
      }
      uVar4 = FUN_00420efb(param_1,CONCAT31((int3)((uint)pbVar5 >> 8),bVar1));
      if (*(uint *)(param_1 + 0x2d0) < uVar4) {
        local_10 = FUN_00420efb(param_1,CONCAT31((int3)((uint)extraout_EDX_00 >> 8),bVar1));
      }
      else {
        local_10 = *(uint *)(param_1 + 0x2d0);
      }
      *(uint *)(param_1 + 0x2d0) = local_10;
      uVar4 = FUN_0042128b(param_1);
      if (*(uint *)(param_1 + 0x2d4) < uVar4) {
        uVar4 = FUN_0042128b(param_1);
      }
      else {
        uVar4 = *(uint *)(param_1 + 0x2d4);
      }
      *(uint *)(param_1 + 0x2d4) = uVar4;
      uVar4 = FUN_004213a3(param_1,CONCAT31((int3)(uVar4 >> 8),bVar1));
      *(uint *)(param_1 + (uint)bVar1 * 4 + 0x2d8) = uVar4;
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

