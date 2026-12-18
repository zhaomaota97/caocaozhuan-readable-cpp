/* Ghidra pseudocode, not original source. Address: 0040dc60 */

undefined1 * __thiscall FUN_0040dc60(void *this,undefined1 *param_1)

{
  *(undefined1 *)this = *param_1;
  *(undefined1 *)((int)this + 1) = param_1[1];
  return param_1 + 2;
}

