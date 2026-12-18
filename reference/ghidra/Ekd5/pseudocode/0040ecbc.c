/* Ghidra pseudocode, not original source. Address: 0040ecbc */

void __thiscall FUN_0040ecbc(void *this,byte param_1)

{
  *(byte *)((int)this + 2) = param_1;
  FUN_0047d239((uint)*(byte *)this,(uint)*(byte *)((int)this + 1),(uint)*(byte *)((int)this + 2));
  return;
}

