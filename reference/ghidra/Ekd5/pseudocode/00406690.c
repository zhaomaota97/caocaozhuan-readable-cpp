/* Ghidra pseudocode, not original source. Address: 00406690 */

void __thiscall FUN_00406690(void *this,byte param_1)

{
  *(byte *)((int)this + 0xd) = *(byte *)((int)this + 0xd) & ~param_1;
  return;
}

