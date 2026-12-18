/* Ghidra pseudocode, not original source. Address: 004093ef */

undefined1 * __thiscall FUN_004093ef(void *this,undefined1 *param_1)

{
  uint local_8;
  
  *(undefined1 *)this = *param_1;
  *(undefined1 *)((int)this + 1) = param_1[1];
  param_1 = param_1 + 2;
  for (local_8 = 0; local_8 < 7; local_8 = local_8 + 1) {
    *(undefined1 *)((int)this + local_8 + 2) = *param_1;
    param_1 = param_1 + 1;
  }
  for (local_8 = 0; local_8 < 0x12; local_8 = local_8 + 1) {
    *(undefined1 *)((int)this + local_8 + 9) = *param_1;
    param_1 = param_1 + 1;
  }
  return param_1;
}

