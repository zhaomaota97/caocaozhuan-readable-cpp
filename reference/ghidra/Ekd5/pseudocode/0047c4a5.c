/* Ghidra pseudocode, not original source. Address: 0047c4a5 */

void __thiscall FUN_0047c4a5(void *this,int param_1)

{
  *(int *)((int)this + 0x10) = param_1;
  if ((*(int *)((int)this + 8) != 0) && (param_1 != 0)) {
    while (*(int *)((int)this + 0x14) == 0) {
      FUN_0047eac4();
    }
  }
  return;
}

