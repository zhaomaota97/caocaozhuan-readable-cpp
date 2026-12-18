/* Ghidra pseudocode, not original source. Address: 0044df61 */

void FUN_0044df61(int param_1)

{
  byte bVar1;
  undefined3 extraout_var;
  int iVar2;
  uint uVar3;
  undefined1 *puVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  uint local_20;
  uint local_14;
  uint local_c;
  byte local_8;
  byte local_7;
  
  FUN_0045f710(&local_8);
  for (local_14 = -(uint)(param_1 != 0) & 0x23; local_14 < (-(uint)(param_1 != 0) & 0x50) + 0x23;
      local_14 = local_14 + 1) {
    bVar1 = FUN_004066e0(&DAT_004b2c50 + local_14 * 0x24,0x10);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      iVar2 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + local_14 * 0x24));
      local_20 = FUN_0040721b(&DAT_004a1b68 + iVar2 * 0x48,extraout_EDX);
      local_20 = local_20 / 10;
      if (local_20 == 0) {
        local_20 = 1;
      }
      local_c = local_20;
      uVar3 = FUN_00472c90((int)(&DAT_004b2c50 + local_14 * 0x24));
      if (uVar3 <= local_20) {
        iVar2 = FUN_00472c90((int)(&DAT_004b2c50 + local_14 * 0x24));
        local_c = iVar2 - 1;
      }
      puVar4 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + local_14 * 0x24));
      FUN_004065a0(&local_8,puVar4);
      FUN_0045503f(&DAT_004b4250,local_8,local_7);
      FUN_00450984((byte)local_14,0xff,local_c,0,0,0,0,1);
      iVar2 = FUN_00472c90((int)(&DAT_004b2c50 + local_14 * 0x24));
      FUN_0043f6cd((int *)(&DAT_004b2c50 + local_14 * 0x24),extraout_EDX_00,iVar2 - local_c);
      uVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + local_14 * 0x24));
      FUN_00479a01(uVar3);
    }
  }
  return;
}

