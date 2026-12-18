/* Ghidra pseudocode, not original source. Address: 00418da0 */

void __thiscall FUN_00418da0(void *this,byte param_1)

{
  *(byte *)((int)this + 0x1e) = *(byte *)((int)this + 0x1e) & ~param_1;
  return;
}

