/* Ghidra pseudocode, not original source. Address: 0042ae10 */

void __thiscall FUN_0042ae10(void *this,ushort param_1,ushort param_2)

{
  *(ushort *)((int)this + 0x28) = *(ushort *)((int)this + 0x28) & ~param_2;
  *(ushort *)((int)this + 0x28) = *(ushort *)((int)this + 0x28) | param_1 & param_2;
  return;
}

