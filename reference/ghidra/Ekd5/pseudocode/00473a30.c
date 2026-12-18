/* Ghidra pseudocode, not original source. Address: 00473a30 */

void __thiscall FUN_00473a30(void *this,int param_1)

{
  if (*(int *)((int)this + 0x10) != param_1) {
    FUN_00473a5b(this,0);
    *(int *)((int)this + 0x10) = param_1;
  }
  return;
}

