/* Ghidra pseudocode, not original source. Address: 0041d3d9 */

void __fastcall FUN_0041d3d9(byte *param_1)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined8 uVar5;
  
  bVar1 = FUN_0045533d(&DAT_004b4250,param_1[2],param_1[0x18],'\x04',*param_1);
  param_1[3] = bVar1;
  if (param_1[3] != 0xff) {
    *(undefined **)(param_1 + 8) = &DAT_004b2c50 + (uint)param_1[3] * 0x24;
    iVar3 = FUN_0045f670(*(undefined4 **)(param_1 + 8));
    *(undefined **)(param_1 + 0x10) = &DAT_004a1b68 + iVar3 * 0x48;
    iVar3 = FUN_0041c4e9(CONCAT31((int3)((uint)param_1 >> 8),*param_1),
                         CONCAT31((int3)((uint)extraout_ECX >> 8),param_1[3]),0);
    if (iVar3 != 0) {
      FUN_0041c762(param_1,-1);
      iVar3 = 1;
      bVar1 = FUN_00406650(*(int *)(param_1 + 0x10));
      bVar2 = FUN_0041dd70(*(int *)(param_1 + 0x14));
      FUN_00408950(*(void **)(param_1 + 0x10),(uint)bVar1 + (uint)bVar2,iVar3);
      uVar4 = FUN_0040721b(*(void **)(param_1 + 0x10),extraout_EDX);
      FUN_0043f6cd(*(int **)(param_1 + 8),param_1,uVar4);
      uVar5 = FUN_0040724a(*(void **)(param_1 + 0x10),extraout_EDX_00);
      FUN_0043f70e(*(int **)(param_1 + 8),(int)((ulonglong)uVar5 >> 0x20),(uint)uVar5);
    }
  }
  return;
}

