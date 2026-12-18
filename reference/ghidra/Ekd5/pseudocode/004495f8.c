/* Ghidra pseudocode, not original source. Address: 004495f8 */

undefined4 __fastcall FUN_004495f8(int param_1)

{
  byte bVar1;
  bool bVar2;
  undefined4 uVar3;
  int iVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  *(undefined1 *)(param_1 + 0x10) = 0xff;
  *(undefined1 *)(param_1 + 0x3c) = 0xff;
  *(undefined **)(param_1 + 4) = &DAT_004a1b68 + *(int *)(param_1 + 0xc) * 0x48;
  *(undefined **)(param_1 + 0x30) = &DAT_004a1b68 + *(int *)(param_1 + 0x38) * 0x48;
  bVar1 = FUN_00477adc(*(ushort **)(param_1 + 4));
  *(byte *)(param_1 + 0x11) = bVar1;
  bVar1 = FUN_00477adc(*(ushort **)(param_1 + 0x30));
  *(byte *)(param_1 + 0x3d) = bVar1;
  if ((*(char *)(param_1 + 0x11) == -1) || (*(char *)(param_1 + 0x3d) == -1)) {
    uVar3 = 0;
  }
  else {
    *(undefined **)(param_1 + 8) = &DAT_004b2c50 + (uint)*(byte *)(param_1 + 0x11) * 0x24;
    *(undefined **)(param_1 + 0x34) = &DAT_004b2c50 + (uint)*(byte *)(param_1 + 0x3d) * 0x24;
    iVar4 = FUN_00455e44(0x4b4250);
    *(char *)(param_1 + 0x5c) = (char)(iVar4 / 0x30);
    iVar4 = FUN_00455e6b(0x4b4250);
    *(char *)(param_1 + 0x5d) = (char)(iVar4 / 0x30);
    *(undefined1 *)(param_1 + 0x62) = 0xd;
    *(undefined1 *)(param_1 + 99) = 8;
    *(char *)(param_1 + 0x5e) =
         (char)((int)((uint)*(byte *)(param_1 + 0x5c) - (uint)*(byte *)(param_1 + 0x62)) / 2);
    *(char *)(param_1 + 0x5f) =
         (char)((int)((uint)*(byte *)(param_1 + 0x5d) - (uint)*(byte *)(param_1 + 99)) / 2);
    *(char *)(param_1 + 0x60) = *(char *)(param_1 + 0x5e) + *(char *)(param_1 + 0x62);
    *(char *)(param_1 + 0x61) = *(char *)(param_1 + 0x5f) + *(char *)(param_1 + 99);
    iVar4 = FUN_00455e44(0x4b4250);
    *(int *)(param_1 + 0x68) = iVar4 / 2 + -0x138;
    *(int *)(param_1 + 0x6c) = *(int *)(param_1 + 0x68) + 0x270;
    iVar4 = FUN_00455e6b(0x4b4250);
    *(int *)(param_1 + 0x70) = iVar4 / 2 + -0x88;
    *(int *)(param_1 + 0x74) = *(int *)(param_1 + 0x70) + 0x180;
    *(undefined4 *)(param_1 + 0x78) = *(undefined4 *)(param_1 + 0x68);
    *(undefined4 *)(param_1 + 0x7c) = *(undefined4 *)(param_1 + 0x6c);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x68) + 0x18;
    *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x70) + 0x18;
    *(int *)(param_1 + 0x40) = *(int *)(param_1 + 0x6c) + -0x58;
    *(int *)(param_1 + 0x44) = *(int *)(param_1 + 0x74) + -0x68;
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x14) + 0x60;
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x18) + 8;
    *(int *)(param_1 + 0x48) = *(int *)(param_1 + 0x40) + -0x160;
    *(int *)(param_1 + 0x4c) = *(int *)(param_1 + 0x44) + 8;
    *(uint *)(param_1 + 0x24) =
         *(int *)(param_1 + 0x68) + -0x90 +
         ((uint)(*(int *)(param_1 + 0x6c) - *(int *)(param_1 + 0x68)) >> 1);
    *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x24) + 0xc0;
    *(undefined4 *)(param_1 + 0x28) = 0x60;
    *(undefined4 *)(param_1 + 0x54) = 0x60;
    *(uint *)(param_1 + 0x80) =
         *(int *)(param_1 + 0x70) + -0x30 +
         ((uint)(*(int *)(param_1 + 0x74) - *(int *)(param_1 + 0x70)) >> 1);
    bVar2 = FUN_00425af0(*(void **)(param_1 + 8),8);
    *(uint *)(param_1 + 0x2c) = CONCAT31(extraout_var,bVar2);
    bVar2 = FUN_00425af0(*(void **)(param_1 + 0x34),8);
    *(uint *)(param_1 + 0x58) = CONCAT31(extraout_var_00,bVar2);
    *(undefined4 *)(param_1 + 0x84) = 0;
    uVar3 = 1;
  }
  return uVar3;
}

