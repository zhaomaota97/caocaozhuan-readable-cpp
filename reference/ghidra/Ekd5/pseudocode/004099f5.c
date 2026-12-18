/* Ghidra pseudocode, not original source. Address: 004099f5 */

int __thiscall FUN_004099f5(void *this,undefined4 *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined4 local_2c;
  undefined4 local_20;
  undefined4 local_1c;
  
  iVar1 = *(int *)this;
  uVar2 = FUN_00409bf2(this);
  iVar3 = FUN_00409c11(this);
  uVar6 = (int)uVar2 >> 0x1f;
  if (((uVar2 ^ uVar6) - uVar6 & 3 ^ uVar6) == uVar6) {
    local_2c = 0;
  }
  else {
    local_2c = 4 - (((uVar2 ^ uVar6) - uVar6 & 3 ^ uVar6) - uVar6);
  }
  if (*(int *)((int)this + 4) != 0) {
    FUN_00481020(*(undefined **)((int)this + 4));
  }
  uVar4 = FUN_00480ff0(0);
  uVar5 = FUN_00480fe0(*(uint *)(iVar1 + 0x14));
  *(undefined4 *)((int)this + 4) = uVar5;
  FUN_00480ff0(uVar4);
  if (*(int *)((int)this + 4) != 0) {
    local_1c = *(undefined4 **)((int)this + 4);
    for (local_20 = 0; local_20 < iVar3; local_20 = local_20 + 1) {
      FUN_004807f0(local_1c,param_1,uVar2);
      param_1 = (undefined4 *)((int)param_1 + uVar2);
      local_1c = (undefined4 *)((int)local_1c + uVar2 + local_2c);
    }
  }
  return *(int *)((int)this + 4);
}

