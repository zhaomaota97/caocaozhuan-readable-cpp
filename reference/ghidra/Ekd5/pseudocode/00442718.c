/* Ghidra pseudocode, not original source. Address: 00442718 */

void __thiscall FUN_00442718(void *this,byte param_1)

{
  *(byte *)((int)this + 0xd) = *(byte *)((int)this + 0xd) & ~param_1;
  *(byte *)((int)this + 0xd) = *(byte *)((int)this + 0xd) | param_1;
  return;
}

