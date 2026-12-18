/* Ghidra pseudocode, not original source. Address: 0040979d */

undefined4 __thiscall FUN_0040979d(void *this,undefined4 *param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int local_14;
  char *local_10;
  char *local_c;
  
  FUN_00409caa(this);
  uVar2 = FUN_00480ff0(0);
  uVar3 = FUN_00480fe0(0x428);
  *(undefined4 *)this = uVar3;
  FUN_00480ff0(uVar2);
  if (*(int *)this != 0) {
    puVar1 = *(undefined4 **)this;
    *puVar1 = 0x28;
    puVar1[1] = param_2;
    puVar1[2] = -param_3;
    *(undefined2 *)(puVar1 + 3) = 1;
    *(undefined2 *)((int)puVar1 + 0xe) = 8;
    puVar1[4] = 0;
    puVar1[5] = ((int)(param_2 + 3 + (param_2 + 3 >> 0x1f & 3U)) >> 2) * 4 * param_3;
    puVar1[6] = 0;
    puVar1[7] = 0;
    puVar1[8] = 0x100;
    puVar1[9] = 0;
    local_c = (char *)(*(int *)this + 0x28);
    local_10 = &DAT_00497770;
    for (local_14 = 0; local_14 < 0x100; local_14 = local_14 + 1) {
      *local_c = *local_10 << 4;
      local_c[2] = local_10[1] << 4;
      local_c[1] = local_10[2] << 4;
      local_10 = local_10 + 3;
      local_c = local_c + 4;
    }
    iVar4 = FUN_004099f5(this,param_1);
    if (iVar4 != 0) {
      *(undefined4 *)((int)this + 0x18) = 1;
      return 1;
    }
  }
  FUN_00474bd7(&DAT_00486ef0);
  FUN_00481020(*(undefined **)this);
  FUN_00481020(*(undefined **)((int)this + 4));
  *(undefined4 *)this = 0;
  *(undefined4 *)((int)this + 4) = 0;
  return 0;
}

