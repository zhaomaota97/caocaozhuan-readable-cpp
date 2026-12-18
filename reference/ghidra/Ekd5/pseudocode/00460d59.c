/* Ghidra pseudocode, not original source. Address: 00460d59 */

void __fastcall FUN_00460d59(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  byte *pbVar3;
  
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  puVar1 = (undefined4 *)FUN_00461c90(0x4b3d08);
  param_1[0xe] = *puVar1;
  iVar2 = FUN_00461c90(0x4b3d08);
  param_1[0xf] = *(undefined4 *)(iVar2 + 4);
  iVar2 = FUN_00461c90(0x4b3d08);
  param_1[0x10] = *(undefined4 *)(iVar2 + 8);
  iVar2 = FUN_00461c90(0x4b3d08);
  param_1[0x11] = *(undefined4 *)(iVar2 + 0xc);
  puVar1 = (undefined4 *)FUN_00461c90(0x4b3d08);
  param_1[10] = *puVar1;
  iVar2 = FUN_00461c90(0x4b3d08);
  param_1[0xb] = *(undefined4 *)(iVar2 + 4);
  iVar2 = FUN_00461c90(0x4b3d08);
  param_1[0xc] = *(undefined4 *)(iVar2 + 8);
  iVar2 = FUN_00461c90(0x4b3d08);
  param_1[0xd] = *(undefined4 *)(iVar2 + 0xc);
  param_1[0x12] = param_1[0xc] - param_1[10];
  param_1[0x13] = param_1[0xd] - param_1[0xb];
  pbVar3 = (byte *)FUN_00461c70(0x4b3d08);
  param_1[6] = (uint)*pbVar3;
  iVar2 = FUN_00461c70(0x4b3d08);
  param_1[7] = (uint)*(byte *)(iVar2 + 1);
  iVar2 = FUN_00455f7c(0x4b4250);
  param_1[8] = param_1[6] + -1 + (iVar2 * 6) / 0x30;
  iVar2 = FUN_00455fa3(0x4b4250);
  param_1[9] = param_1[7] + -1 + (iVar2 * 6) / 0x30;
  *param_1 = 0;
  return;
}

