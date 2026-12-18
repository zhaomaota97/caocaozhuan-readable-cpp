/* Ghidra pseudocode, not original source. Address: 0040ff90 */

undefined4 __thiscall FUN_0040ff90(void *this,int param_1,int param_2)

{
  undefined4 uVar1;
  int local_10;
  undefined1 *local_c;
  int local_8;
  
  if (*(int *)((int)this + 0x1c) == 0) {
    uVar1 = 0;
  }
  else if (param_1 == *(int *)((int)this + 0x18)) {
    for (local_8 = 0; local_8 < *(int *)((int)this + 0x18); local_8 = local_8 + 1) {
      if (*(int *)(*(int *)((int)this + 0x1c) + local_8 * 4) == 0) {
        FUN_00481020(*(undefined **)((int)this + 0x1c));
        return 0;
      }
      local_c = *(undefined1 **)(*(int *)((int)this + 0x1c) + local_8 * 4);
      for (local_10 = 0; local_10 < *(int *)(param_2 + local_8 * 4); local_10 = local_10 + 1) {
        *local_c = 0xff;
        local_c = local_c + 1;
      }
    }
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

