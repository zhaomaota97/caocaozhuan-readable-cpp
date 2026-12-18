/* Ghidra pseudocode, not original source. Address: 00423edc */

void __fastcall FUN_00423edc(byte *param_1)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  uint uVar4;
  undefined4 extraout_ECX;
  byte *extraout_EDX;
  byte *pbVar5;
  undefined4 extraout_EDX_00;
  byte bVar6;
  int iVar7;
  uint local_14;
  
  bVar1 = FUN_0045533d(&DAT_004b4250,param_1[1],param_1[0x2c9],'\x02',*param_1);
  param_1[0xc] = bVar1;
  if ((param_1[0xc] != 0xff) &&
     (iVar2 = FUN_00420422(*param_1,param_1[1],param_1[0xc],*(int *)(param_1 + 0x4a8)), iVar2 != 0))
  {
    FUN_00425349(param_1,0);
    bVar1 = 0;
    while (param_1[bVar1 + 0xd] != 0xff) {
      param_1[0xc] = param_1[bVar1 + 0xd];
      pbVar3 = (byte *)FUN_0047fb13(8);
      pbVar5 = extraout_EDX;
      switch(pbVar3) {
      case (byte *)0x0:
        iVar7 = 0;
        bVar6 = *param_1;
        iVar2 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24));
        uVar4 = FUN_0043bfaa(*(void **)(param_1 + 8),
                             (int *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24),
                             &DAT_004a1b68 + iVar2 * 0x48,bVar6,iVar7);
        *(uint *)(param_1 + (uint)bVar1 * 4 + 0x84) = uVar4;
        param_1[bVar1 + 0x255] = 0x40;
        pbVar5 = param_1;
        break;
      case (byte *)0x1:
        (param_1 + 0x255)[(int)(uint)bVar1] = 0x71;
        pbVar5 = (byte *)(uint)bVar1;
        break;
      case (byte *)0x2:
        param_1[bVar1 + 0x255] = 0x72;
        pbVar5 = param_1;
        break;
      case (byte *)0x3:
        param_1[bVar1 + 0x255] = 0x74;
        pbVar5 = pbVar3;
        break;
      case (byte *)0x4:
        iVar7 = 0;
        bVar6 = 0x21;
        iVar2 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24));
        uVar4 = FUN_0043bfaa(*(void **)(param_1 + 8),
                             (int *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24),
                             &DAT_004a1b68 + iVar2 * 0x48,bVar6,iVar7);
        *(uint *)(param_1 + (uint)bVar1 * 4 + 0x84) = uVar4;
        param_1[bVar1 + 0x255] = 0x70;
        pbVar5 = param_1;
        break;
      case (byte *)0x5:
        (param_1 + 0x255)[(int)(uint)bVar1] = 0x6f;
        pbVar5 = (byte *)(uint)bVar1;
        break;
      case (byte *)0x6:
        param_1[bVar1 + 0x255] = 0xaf;
        pbVar5 = param_1;
        break;
      case (byte *)0x7:
        uVar4 = FUN_0043c548(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24,*param_1,
                             CONCAT31((int3)((uint)extraout_ECX >> 8),param_1[1]),0);
        *(uint *)(param_1 + (uint)bVar1 * 4 + 0x84) = -uVar4;
        param_1[bVar1 + 0x255] = 0x80;
        pbVar5 = param_1;
      }
      uVar4 = FUN_00420efb(param_1,CONCAT31((int3)((uint)pbVar5 >> 8),bVar1));
      if (*(uint *)(param_1 + 0x2d0) < uVar4) {
        local_14 = FUN_00420efb(param_1,CONCAT31((int3)((uint)extraout_EDX_00 >> 8),bVar1));
      }
      else {
        local_14 = *(uint *)(param_1 + 0x2d0);
      }
      *(uint *)(param_1 + 0x2d0) = local_14;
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

