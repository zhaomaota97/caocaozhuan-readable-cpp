/* Ghidra pseudocode, not original source. Address: 00424e9e */

void __fastcall FUN_00424e9e(byte *param_1)

{
  byte bVar1;
  undefined2 *puVar2;
  uint uVar3;
  int iVar4;
  byte bVar5;
  undefined8 uVar6;
  byte bVar7;
  int iVar8;
  uint local_48;
  uint local_44;
  int local_3c;
  int local_38;
  byte local_20 [28];
  
  bVar1 = FUN_0045533d(&DAT_004b4250,param_1[1],param_1[0x2c9],'\x02',*param_1);
  local_20[0] = bVar1;
  if (bVar1 != 0xff) {
    param_1[0xc] = param_1[1];
    FUN_00425349(param_1,0);
    param_1[0xd] = local_20[0];
    bVar1 = 0;
    while (param_1[bVar1 + 0xe] != 0xff) {
      bVar1 = bVar1 + 1;
    }
    param_1[0xd] = param_1[1];
    FUN_004218d6(param_1);
    for (bVar5 = 0; bVar5 < bVar1; bVar5 = bVar5 + 1) {
      local_20[bVar5] = param_1[bVar5 + 0xe];
    }
    local_20[bVar1] = 0xff;
    for (bVar5 = 0; bVar5 < 5; bVar5 = bVar5 + 1) {
      param_1[bVar5 + 0xd] = 0xff;
    }
    puVar2 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
    uVar6 = FUN_0044fa7e(CONCAT22((short)((uint)puVar2 >> 0x10),*puVar2));
    local_3c = (int)uVar6;
    local_38 = (int)((ulonglong)uVar6 >> 0x20);
    FUN_00421879(local_3c + 0x18,local_38 + 0x18);
    param_1[0x4b0] = 0;
    param_1[0x4b1] = 0;
    param_1[0x4b2] = 0;
    param_1[0x4b3] = 0;
    bVar5 = 0;
    do {
      while( true ) {
        if (4 < bVar5) goto LAB_004251d0;
        uVar3 = FUN_0047fb13((uint)bVar1);
        param_1[0xd] = local_20[uVar3];
        param_1[0xc] = param_1[0xd];
        iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24));
        if (iVar4 == 0) break;
        bVar5 = bVar5 + 1;
        iVar8 = 0;
        bVar7 = *param_1;
        iVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24));
        uVar3 = FUN_0043bfaa(*(void **)(param_1 + 8),
                             (int *)(&DAT_004b2c50 + (uint)param_1[0xc] * 0x24),
                             &DAT_004a1b68 + iVar4 * 0x48,bVar7,iVar8);
        *(uint *)(param_1 + 0x84) = uVar3;
        if (*(int *)(param_1 + 0x84) == 0) {
          param_1[0x255] = 0;
        }
        else {
          param_1[0x255] = 0x40;
        }
        uVar3 = FUN_00420efb(param_1,0);
        if (*(uint *)(param_1 + 0x2d0) < uVar3) {
          local_44 = FUN_00420efb(param_1,0);
        }
        else {
          local_44 = *(uint *)(param_1 + 0x2d0);
        }
        *(uint *)(param_1 + 0x2d0) = local_44;
        uVar3 = FUN_0042128b(param_1);
        if (*(uint *)(param_1 + 0x2d4) < uVar3) {
          local_48 = FUN_0042128b(param_1);
        }
        else {
          local_48 = *(uint *)(param_1 + 0x2d4);
        }
        *(uint *)(param_1 + 0x2d4) = local_48;
        uVar3 = FUN_004213a3(param_1,0);
        *(uint *)(param_1 + 0x2d8) = uVar3;
        FUN_004214bf(param_1);
        FUN_004224a8(param_1);
      }
      bVar1 = bVar1 - 1;
      local_20[uVar3] = local_20[bVar1];
      local_20[bVar1] = 0xff;
    } while (bVar1 != 0);
LAB_004251d0:
    param_1[0x4ac] = 1;
    param_1[0x4ad] = 0;
    param_1[0x4ae] = 0;
    param_1[0x4af] = 0;
  }
  return;
}

