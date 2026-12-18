/* Ghidra pseudocode, not original source. Address: 00423b2f */

void __fastcall FUN_00423b2f(byte *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  undefined3 extraout_var;
  uint uVar4;
  undefined4 uVar5;
  
  param_1[0x255] = 0;
  bVar1 = *param_1;
  if (bVar1 == 0x3a) {
    uVar4 = FUN_0044a1f9(&DAT_004b3d08,2);
    *(uint *)(param_1 + 0x84) = uVar4 & 0xff;
    param_1[0x255] = 0xc0;
  }
  else if (bVar1 == 0x3b) {
    uVar4 = FUN_0044a1f9(&DAT_004b3d08,0);
    *(uint *)(param_1 + 0x84) = uVar4 & 0xff;
    param_1[0x255] = 0xc1;
  }
  else if (bVar1 == 0x3c) {
    uVar4 = FUN_0044a1f9(&DAT_004b3d08,1);
    *(uint *)(param_1 + 0x84) = uVar4 & 0xff;
    param_1[0x255] = 0xc2;
  }
  FUN_004214bf(param_1);
  if ((param_1[0x255] == 0) ||
     (bVar1 = FUN_0041c2b0(0x4b3d08), *(uint *)(param_1 + 0x84) == (uint)bVar1)) {
    uVar5 = 0x44c00;
    iVar3 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_004014f8(&DAT_004917b0,(uint *)s_MEFF_E5_0048bbf8,0x2d,iVar3,uVar5);
    uVar2 = FUN_00401e3c(&DAT_004917b0);
    if (CONCAT31(extraout_var,uVar2) != 0) {
      FUN_00401e5c(&DAT_004917b0,(void *)0x0);
    }
    FUN_004016ab(&DAT_004917b0);
  }
  else {
    FUN_0047467a(&DAT_004b69b0,0x86,1);
    FUN_00403340(&DAT_004b1b18,0x1e);
    FUN_0042c4e0();
    FUN_00449f91(&DAT_004b3d08,param_1[0x84]);
  }
  uVar4 = FUN_00420efb(param_1,0);
  *(uint *)(param_1 + 0x2d0) = uVar4;
  uVar4 = FUN_0042128b(param_1);
  *(uint *)(param_1 + 0x2d4) = uVar4;
  param_1[0x4ac] = 1;
  param_1[0x4ad] = 0;
  param_1[0x4ae] = 0;
  param_1[0x4af] = 0;
  return;
}

