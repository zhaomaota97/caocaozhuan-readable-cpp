/* Ghidra pseudocode, not original source. Address: 0041a028 */

bool __thiscall FUN_0041a028(void *this,byte param_1)

{
  return ((uint)*(byte *)((int)this + 0x10) & 1 << (param_1 & 0x1f)) == 0;
}

