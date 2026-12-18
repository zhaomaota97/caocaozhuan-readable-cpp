/* Ghidra pseudocode, not original source. Address: 0040ed36 */

void __thiscall FUN_0040ed36(void *this,byte param_1)

{
  *(byte *)this = param_1;
  FUN_0047d239((uint)*(byte *)this,(uint)*(byte *)((int)this + 1),(uint)*(byte *)((int)this + 2));
  return;
}

