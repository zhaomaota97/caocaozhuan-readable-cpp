/* Ghidra pseudocode, not original source. Address: 0042a9b0 */

void __thiscall FUN_0042a9b0(void *this,ushort param_1,ushort param_2)

{
  *(ushort *)this = *(ushort *)this & ~param_2;
  *(ushort *)this = *(ushort *)this | param_1 & param_2;
  return;
}

