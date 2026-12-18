/* Ghidra pseudocode, not original source. Address: 0040ac82 */

undefined4 * __thiscall FUN_0040ac82(void *this,int param_1,int param_2)

{
  FUN_0040b830(this);
  *(int *)((int)this + 0x24) = param_1 * 0x30;
  *(int *)((int)this + 0x28) = param_2 * 0x30;
  *(undefined4 *)((int)this + 0x20) = 0;
  return this;
}

