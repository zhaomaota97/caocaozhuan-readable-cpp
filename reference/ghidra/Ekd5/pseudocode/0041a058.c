/* Ghidra pseudocode, not original source. Address: 0041a058 */

void __thiscall FUN_0041a058(void *this,byte param_1)

{
  *(byte *)((int)this + 0x10) = *(byte *)((int)this + 0x10) & ~(byte)(1 << (param_1 & 0x1f));
  return;
}

