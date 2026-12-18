/* Ghidra pseudocode, not original source. Address: 0043e572 */

void __cdecl FUN_0043e572(int param_1)

{
  bool bVar1;
  byte bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar3;
  undefined3 extraout_var_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar4;
  int local_c;
  
  bVar1 = FUN_00425af0(&DAT_004b2c50 + param_1 * 0x24,2);
  uVar4 = extraout_EDX;
  if ((CONCAT31(extraout_var,bVar1) == 0) &&
     (bVar1 = FUN_00425af0(&DAT_004b2c50 + param_1 * 0x24,4), uVar4 = extraout_EDX_00,
     CONCAT31(extraout_var_00,bVar1) == 0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  iVar3 = FUN_0044015a((int *)(&DAT_004b2c50 + param_1 * 0x24),uVar4);
  if (iVar3 == 0) {
    if (bVar1) {
      local_c = FUN_0043e515(param_1);
      local_c = local_c + 6;
    }
    else {
      local_c = FUN_0043e515(param_1);
      local_c = local_c << 1;
    }
  }
  else {
    local_c = 9;
  }
  if (!bVar1) {
    bVar2 = FUN_004066e0(&DAT_004b2c50 + param_1 * 0x24,2);
    if (CONCAT31(extraout_var_01,bVar2) == 0) {
      bVar2 = FUN_0041c2d0(0x4b3d08);
      if ((bVar2 & 1) != 0) {
        local_c = local_c + 1;
      }
    }
    else {
      bVar2 = FUN_0041c2d0(0x4b3d08);
      if ((int)(uint)bVar2 >> 2 != 0) {
        local_c = local_c + 1;
      }
    }
  }
  FUN_0047fa40(&DAT_004aab80,param_1 * 0x6300 + local_c * 0x900,0,4);
  return;
}

