/* Ghidra pseudocode, not original source. Address: 10003a4a */


undefined4 * __thiscall FUN_10003a4a(void *this,int param_1)

{
  *(undefined ***)this = std::exception::vftable;
  *(int *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 0;
  ___std_exception_copy((int *)(param_1 + 4),(int *)((int)this + 4));
  return this;
}

