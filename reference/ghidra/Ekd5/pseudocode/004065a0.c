/* Ghidra pseudocode, not original source. Address: 004065a0 */

undefined1 * __thiscall FUN_004065a0(void *this,undefined1 *param_1)

{
  *(undefined1 *)this = *param_1;
  *(undefined1 *)((int)this + 1) = param_1[1];
  return this;
}

