/* Ghidra pseudocode, not original source. Address: 0040fe1f */

undefined4 __thiscall FUN_0040fe1f(void *this,undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int local_14;
  int local_10;
  int local_c;
  
  uVar1 = FUN_00480ff0(0);
  if (*(int *)((int)this + 0x1c) != 0) {
    for (local_10 = 0; local_10 < *(int *)((int)this + 0x18); local_10 = local_10 + 1) {
      FUN_00481020(*(undefined **)(*(int *)((int)this + 0x1c) + local_10 * 4));
    }
    FUN_00481020(*(undefined **)((int)this + 0x1c));
  }
  *(undefined4 *)((int)this + 0x18) = param_1;
  uVar2 = FUN_00480fe0(*(int *)((int)this + 0x18) << 2);
  *(undefined4 *)((int)this + 0x1c) = uVar2;
  if (*(int *)((int)this + 0x1c) == 0) {
    FUN_00480ff0(uVar1);
    uVar1 = 0;
  }
  else {
    for (local_c = 0; local_c < *(int *)((int)this + 0x18); local_c = local_c + 1) {
      uVar2 = FUN_00480fe0(*(uint *)(param_2 + local_c * 4));
      *(undefined4 *)(*(int *)((int)this + 0x1c) + local_c * 4) = uVar2;
      if (*(int *)(*(int *)((int)this + 0x1c) + local_c * 4) == 0) {
        for (local_14 = 0; local_14 < local_c; local_14 = local_14 + 1) {
          FUN_00481020(*(undefined **)(*(int *)((int)this + 0x1c) + local_14 * 4));
        }
        FUN_00481020(*(undefined **)((int)this + 0x1c));
        FUN_00480ff0(uVar1);
        return 0;
      }
    }
    FUN_00480ff0(uVar1);
    uVar1 = 1;
  }
  return uVar1;
}

