/* Ghidra pseudocode, not original source. Address: 00428c1e */

uint __cdecl
FUN_00428c1e(ushort param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
            undefined2 param_5,undefined2 param_6,undefined2 param_7,undefined2 param_8,
            undefined2 param_9,void *param_10)

{
  bool bVar1;
  ushort uVar2;
  undefined3 extraout_var;
  int iVar3;
  uint uVar4;
  undefined2 local_14;
  
  local_14 = 1;
  if ((param_1 & 0xf000) == 0x1000) {
    uVar2 = FUN_004268bc(param_1);
    bVar1 = FUN_00426886((uint)uVar2);
    if (CONCAT31(extraout_var,bVar1) == 0) {
      local_14 = 0x4001;
    }
    else {
      iVar3 = FUN_0042689a((int)param_10);
      DAT_0049cee4 = (undefined2)iVar3;
    }
  }
  FUN_0042ac30(param_10,0);
  FUN_0042af50(param_10,param_8);
  FUN_0042ac10(param_10,0);
  FUN_0042acb0(param_10,0);
  FUN_0040e180(param_10,0);
  FUN_0042ac50(param_10,0);
  FUN_0042ad90(param_10,param_2);
  FUN_0042adb0(param_10,param_3);
  FUN_0042aa40(param_10,param_4);
  FUN_0042acd0(param_10,param_5);
  FUN_0042aa60(param_10,param_6);
  FUN_0042ad30(param_10,param_7);
  FUN_0042ae60(param_10,0xffff,0xffff);
  FUN_0042aec0(param_10,0xffff,0xffff);
  FUN_0042af90(param_10,4);
  FUN_0042aef0(param_10,0xffff);
  FUN_0042ae10(param_10,local_14,local_14);
  FUN_0042af30(param_10,param_9);
  FUN_0042a4b0(param_10,param_9);
  uVar4 = FUN_0042689a((int)param_10);
  return uVar4 & 0xffff;
}

