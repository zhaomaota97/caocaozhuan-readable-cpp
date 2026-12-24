/* Ghidra pseudocode, not original source. Address: 10007556 */


undefined4 * __thiscall FUN_10007556(void *this,undefined4 *param_1)

{
  FUN_1000a970(*(LPVOID *)this);
  *(undefined4 *)this = 0;
  *(undefined4 *)this = *param_1;
  *param_1 = 0;
  return this;
}

