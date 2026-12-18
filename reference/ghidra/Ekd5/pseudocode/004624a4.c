/* Ghidra pseudocode, not original source. Address: 004624a4 */

undefined4 * __thiscall FUN_004624a4(void *this,undefined4 param_1,undefined4 param_2)

{
  *(undefined4 *)this = 0;
  *(undefined4 *)((int)this + 4) = param_1;
  *(undefined4 *)((int)this + 8) = param_2;
  return this;
}

