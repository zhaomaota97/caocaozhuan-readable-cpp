/* Ghidra pseudocode, not original source. Address: 10003a8d */


undefined4 * __thiscall FUN_10003a8d(void *this,byte param_1)

{
  *(undefined ***)this = std::exception::vftable;
  FUN_100047d4((undefined4 *)((int)this + 4));
  if ((param_1 & 1) != 0) {
    FUN_10002f2b(this);
  }
  return this;
}

