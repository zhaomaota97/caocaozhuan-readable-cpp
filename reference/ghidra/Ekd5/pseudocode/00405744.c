/* Ghidra pseudocode, not original source. Address: 00405744 */

void __fastcall FUN_00405744(byte *param_1)

{
  undefined2 uVar1;
  byte bVar2;
  byte bVar3;
  bool bVar4;
  undefined2 *puVar5;
  undefined3 extraout_var;
  undefined4 extraout_EDX;
  ushort local_d8 [102];
  undefined2 local_c;
  undefined1 local_8;
  
  param_1[1] = param_1[0x10];
  FUN_00403b8f((int)param_1);
  local_8 = FUN_0043e320((int)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
  FUN_00435829(param_1[1],*param_1);
  FUN_00403d85(param_1,0);
  FUN_00406670(&DAT_004b2c50 + (uint)param_1[1] * 0x24,local_8);
  FUN_00435829(param_1[1],0xff);
  puVar5 = (undefined2 *)FUN_00403360(*(int *)(param_1 + 0xc));
  uVar1 = *puVar5;
  local_c._1_1_ = (byte)((ushort)uVar1 >> 8);
  bVar2 = local_c._1_1_;
  local_c._0_1_ = (byte)uVar1;
  bVar3 = (byte)local_c;
  local_c = uVar1;
  FUN_00455123(&DAT_004b4250,bVar3,bVar2,CONCAT31((int3)((uint)extraout_EDX >> 8),param_1[1]));
  if (*(int *)(param_1 + 0x604) != 0) {
    bVar4 = FUN_0047fb32(0x19);
    if (CONCAT31(extraout_var,bVar4) != 0) {
      FUN_0040c02f((int)local_d8,*(int *)(param_1 + 4));
      FUN_0043fcc9(*(int *)(param_1 + 0xc));
      FUN_0045965d(local_d8,*(uint *)(param_1 + 4));
    }
  }
  FUN_004044e9();
  return;
}

