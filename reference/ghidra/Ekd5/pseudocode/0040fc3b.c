/* Ghidra pseudocode, not original source. Address: 0040fc3b */

void __thiscall FUN_0040fc3b(void *this,int param_1)

{
  *(int *)((int)this + 8) = *(int *)((int)this + 8) + param_1;
  *(int *)((int)this + 0xc) = *(int *)((int)this + 0xc) + param_1;
  return;
}

