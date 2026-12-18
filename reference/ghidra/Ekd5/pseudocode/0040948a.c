/* Ghidra pseudocode, not original source. Address: 0040948a */

undefined1 * __thiscall FUN_0040948a(void *this,undefined1 *param_1)

{
  uint local_8;
  
  for (local_8 = 0; local_8 < 0x1e; local_8 = local_8 + 1) {
    *(undefined1 *)((int)this + local_8) = *param_1;
    param_1 = param_1 + 1;
  }
  for (local_8 = 0; local_8 < 0x1e; local_8 = local_8 + 1) {
    *(undefined1 *)((int)this + local_8 + 0x1e) = *param_1;
    param_1 = param_1 + 1;
  }
  return param_1;
}

