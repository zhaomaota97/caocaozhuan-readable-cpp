/* Ghidra pseudocode, not original source. Address: 0040eb97 */

void __thiscall FUN_0040eb97(void *this,int param_1)

{
  undefined4 local_c;
  
  if ((uint)(param_1 + *(int *)((int)this + 0x14)) < *(uint *)((int)this + 0x18)) {
    local_c = param_1 + *(int *)((int)this + 0x14);
  }
  else {
    local_c = *(int *)((int)this + 0x18);
  }
  *(int *)((int)this + 8) = local_c;
  return;
}

