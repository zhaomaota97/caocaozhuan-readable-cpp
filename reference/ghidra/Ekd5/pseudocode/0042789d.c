/* Ghidra pseudocode, not original source. Address: 0042789d */

undefined4 __cdecl FUN_0042789d(ushort param_1,short param_2,short param_3,short param_4)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  ushort uVar6;
  short local_20;
  short local_18;
  ushort local_14;
  short local_10;
  ushort local_c;
  short local_8;
  
  local_14 = param_2 - 0x28;
  if ((short)param_1 < 0) {
    local_8 = param_1 + param_3;
    iVar5 = (int)local_8;
    if (iVar5 < 1) {
      return (uint)(ushort)(local_8 >> 0xf) << 0x10;
    }
    local_c = 0;
    local_8 = param_3 - local_8;
  }
  else {
    if (0x27f < (short)param_1) {
      return (uint)(ushort)((short)param_1 >> 0xf) << 0x10;
    }
    local_18 = param_1 + param_3 + -0x280;
    iVar5 = (int)local_18;
    if (iVar5 < 0) {
      local_18 = 0;
    }
    local_8 = local_18;
    local_c = param_1;
  }
  uVar3 = (ushort)((uint)iVar5 >> 0x10);
  if ((short)local_14 < 0) {
    local_10 = local_14 + param_4;
    if (local_10 < 1) {
      return (uint)uVar3 << 0x10;
    }
    local_14 = 0;
    local_10 = param_4 - local_10;
  }
  else {
    if (399 < (short)local_14) {
      return (uint)uVar3 << 0x10;
    }
    local_20 = local_14 + param_4 + -400;
    if (local_20 < 0) {
      local_20 = 0;
    }
    local_10 = local_20;
  }
  sVar1 = (short)((int)(uint)local_14 >> 3);
  uVar6 = 2;
  sVar2 = FUN_00427837((uint)local_14 + (uint)(ushort)(param_4 - local_10));
  uVar3 = sVar2 - sVar1;
  uVar4 = FUN_00427837((uint)local_c + (uint)(ushort)(param_3 - local_8));
  iVar5 = (uint)uVar4 - ((int)(uint)local_c >> 3);
  FUN_00427789(CONCAT22((short)((uint)iVar5 >> 0x10),(short)((int)(uint)local_c >> 3)),
               CONCAT22(extraout_var_00,sVar1),(ushort)iVar5,uVar3,uVar6);
  return CONCAT22(extraout_var,1);
}

