/* Ghidra pseudocode, not original source. Address: 00423cc0 */

void __fastcall FUN_00423cc0(byte *param_1)

{
  int iVar1;
  uint uVar2;
  
  param_1[0xd] = param_1[1];
  param_1[0xc] = param_1[0xd];
  FUN_0045461c(&DAT_004b4250);
  iVar1 = FUN_00420422(*param_1,param_1[1],param_1[0xc],*(int *)(param_1 + 0x4a8));
  if (iVar1 != 0) {
    param_1[0x255] = param_1[0x254];
    FUN_004214bf(param_1);
    FUN_004224a8(param_1);
    uVar2 = FUN_00420efb(param_1,0);
    *(uint *)(param_1 + 0x2d0) = uVar2;
    uVar2 = FUN_0042128b(param_1);
    *(uint *)(param_1 + 0x2d4) = uVar2;
    param_1[0x4ac] = 1;
    param_1[0x4ad] = 0;
    param_1[0x4ae] = 0;
    param_1[0x4af] = 0;
  }
  return;
}

