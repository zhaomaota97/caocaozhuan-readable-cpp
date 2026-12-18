/* Ghidra pseudocode, not original source. Address: 0040ebfc */

void __thiscall FUN_0040ebfc(void *this,uint param_1)

{
  uint uVar1;
  
  uVar1 = (*(int *)((int)this + 0x10) - *(int *)((int)this + 0xc)) + 1;
  for (; uVar1 <= param_1; param_1 = param_1 - uVar1) {
  }
  *(uint *)((int)this + 0x1c) = param_1 + *(int *)((int)this + 0xc);
  return;
}

