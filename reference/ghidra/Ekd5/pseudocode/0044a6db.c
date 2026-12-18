/* Ghidra pseudocode, not original source. Address: 0044a6db */

void __fastcall FUN_0044a6db(int param_1)

{
  int iVar1;
  
  FUN_0047cae3(3);
  FUN_0047d1ca(7);
  if (*(int *)(param_1 + 0x51c) != 0) {
    FUN_004611fa(*(byte **)(param_1 + 0x50c),*(HGLOBAL *)(param_1 + 0x510),
                 *(byte **)(param_1 + 0x514),*(HGLOBAL *)(param_1 + 0x518),1);
    *(undefined4 *)(param_1 + 0x51c) = 0;
  }
  if (*(int *)(param_1 + 0x51c) == 0) {
    iVar1 = FUN_00455da8(0x4b4250);
    *(uint *)(param_1 + 0x50c) = (iVar1 * 6) / 0x30 + (uint)*(byte *)(param_1 + 0x508);
    iVar1 = FUN_00455dcf(0x4b4250);
    *(uint *)(param_1 + 0x510) = (iVar1 * 6) / 0x30 + (uint)*(byte *)(param_1 + 0x509);
    iVar1 = FUN_00455e44(0x4b4250);
    *(int *)(param_1 + 0x514) = *(int *)(param_1 + 0x50c) + -1 + (iVar1 * 6) / 0x30;
    iVar1 = FUN_00455e6b(0x4b4250);
    *(int *)(param_1 + 0x518) = *(int *)(param_1 + 0x510) + -1 + (iVar1 * 6) / 0x30;
    FUN_004611fa(*(byte **)(param_1 + 0x50c),*(HGLOBAL *)(param_1 + 0x510),
                 *(byte **)(param_1 + 0x514),*(HGLOBAL *)(param_1 + 0x518),0);
    *(undefined4 *)(param_1 + 0x51c) = 1;
  }
  FUN_0047cae3(0);
  return;
}

