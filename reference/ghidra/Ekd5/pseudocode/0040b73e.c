/* Ghidra pseudocode, not original source. Address: 0040b73e */

undefined4 * __thiscall FUN_0040b73e(void *this,undefined4 param_1,undefined4 param_2)

{
  *(undefined4 *)this = param_1;
  *(undefined4 *)((int)this + 4) = param_2;
  return this;
}

