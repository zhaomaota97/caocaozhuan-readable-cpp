/* Ghidra pseudocode, not original source. Address: 10003e2c */


undefined4 * __thiscall FUN_10003e2c(void *this,byte param_1)

{
  *(undefined ***)this = type_info::vftable;
  if ((param_1 & 1) != 0) {
    FUN_10002f2b(this);
  }
  return this;
}

