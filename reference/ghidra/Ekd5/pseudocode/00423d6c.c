/* Ghidra pseudocode, not original source. Address: 00423d6c */

void __fastcall FUN_00423d6c(byte *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  param_1[0xd] = param_1[1];
  param_1[0xc] = param_1[0xd];
  iVar1 = FUN_00420422(*param_1,param_1[1],param_1[0xc],*(int *)(param_1 + 0x4a8));
  if (iVar1 != 0) {
    param_1[0x255] = param_1[0x254];
    uVar2 = FUN_00472c90(*(int *)(param_1 + 8));
    if (uVar2 < 0x33) {
      iVar1 = FUN_00472c90(*(int *)(param_1 + 8));
      *(int *)(param_1 + 0x88) = iVar1 + -1;
      *(int *)(param_1 + 0x84) = -(*(int *)(param_1 + 0x88) / 2);
    }
    else {
      param_1[0x88] = 0x32;
      param_1[0x89] = 0;
      param_1[0x8a] = 0;
      param_1[0x8b] = 0;
      param_1[0x84] = 0xe7;
      param_1[0x85] = 0xff;
      param_1[0x86] = 0xff;
      param_1[0x87] = 0xff;
    }
    iVar1 = FUN_0045f670(*(undefined4 **)(param_1 + 8));
    iVar1 = FUN_0040724a(&DAT_004a1b68 + iVar1 * 0x48,extraout_EDX);
    iVar3 = FUN_00472840(*(int *)(param_1 + 8));
    if (*(int *)(param_1 + 0x84) < -(iVar1 - iVar3)) {
      iVar1 = FUN_0045f670(*(undefined4 **)(param_1 + 8));
      iVar1 = FUN_0040724a(&DAT_004a1b68 + iVar1 * 0x48,extraout_EDX_00);
      iVar3 = FUN_00472840(*(int *)(param_1 + 8));
      *(int *)(param_1 + 0x84) = -(iVar1 - iVar3);
    }
    FUN_004214bf(param_1);
    uVar2 = FUN_00420efb(param_1,0);
    *(uint *)(param_1 + 0x2d0) = uVar2;
    uVar2 = FUN_0042128b(param_1);
    *(uint *)(param_1 + 0x2d4) = uVar2;
    FUN_004224a8(param_1);
    param_1[0x4ac] = 1;
    param_1[0x4ad] = 0;
    param_1[0x4ae] = 0;
    param_1[0x4af] = 0;
  }
  return;
}

