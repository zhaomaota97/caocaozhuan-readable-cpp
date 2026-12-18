/* Ghidra pseudocode, not original source. Address: 0040ec84 */

void __thiscall FUN_0040ec84(void *this,byte param_1)

{
  *(byte *)((int)this + 1) = param_1;
  FUN_0047d239((uint)*(byte *)this,(uint)*(byte *)((int)this + 1),(uint)*(byte *)((int)this + 2));
  return;
}

