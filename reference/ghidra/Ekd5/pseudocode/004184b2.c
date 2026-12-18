/* Ghidra pseudocode, not original source. Address: 004184b2 */

bool __thiscall FUN_004184b2(void *this,int param_1)

{
  return *(int *)((int)this + param_1 * 4 + 0x38) != 0;
}

