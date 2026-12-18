/* Ghidra pseudocode, not original source. Address: 0041ce3d */

void __fastcall FUN_0041ce3d(byte *param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  undefined1 *puVar4;
  undefined4 extraout_ECX;
  
  bVar1 = FUN_0045533d(&DAT_004b4250,param_1[2],param_1[0x18],'\x04',*param_1);
  param_1[3] = bVar1;
  if (param_1[3] != 0xff) {
    *(undefined **)(param_1 + 8) = &DAT_004b2c50 + (uint)param_1[3] * 0x24;
    iVar2 = FUN_0041c4e9(CONCAT31((int3)((uint)param_1 >> 8),*param_1),
                         CONCAT31((int3)((uint)(&DAT_004b2c50 + (uint)param_1[3] * 0x24) >> 8),
                                  param_1[3]),0);
    if (iVar2 != 0) {
      uVar3 = FUN_0043c42e(*(void **)(param_1 + 8),CONCAT31((int3)((uint)iVar2 >> 8),*param_1));
      FUN_0041c762(param_1,-1);
      puVar4 = (undefined1 *)FUN_00403360(*(int *)(param_1 + 8));
      FUN_004065a0(param_1 + 0x19,puVar4);
      FUN_00455123(&DAT_004b4250,param_1[0x19],param_1[0x1a],
                   CONCAT31((int3)((uint)extraout_ECX >> 8),param_1[2]));
      FUN_00450984(param_1[3],param_1[2],0,-(uVar3 & 0xff),0,0,0,1);
      iVar2 = FUN_00472840(*(int *)(param_1 + 8));
      FUN_0043f70e(*(int **)(param_1 + 8),param_1,iVar2 + (uVar3 & 0xff));
    }
  }
  return;
}

