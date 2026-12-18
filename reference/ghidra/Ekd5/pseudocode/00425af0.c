/* Ghidra pseudocode, not original source. Address: 00425af0 */

bool __thiscall FUN_00425af0(void *this,byte param_1)

{
  return (*(byte *)((int)this + 0xd) & param_1) == param_1;
}

