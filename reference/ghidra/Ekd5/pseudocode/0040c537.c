/* Ghidra pseudocode, not original source. Address: 0040c537 */

undefined1 * __thiscall FUN_0040c537(void *this,undefined1 *param_1)

{
  uint local_10;
  undefined1 *local_c;
  undefined1 *local_8;
  
  local_8 = param_1;
  local_c = this;
  for (local_10 = 0; local_10 < 0x10; local_10 = local_10 + 1) {
    *local_c = *local_8;
    local_c = local_c + 1;
    local_8 = local_8 + 1;
  }
  *local_c = 0;
  *(undefined1 *)((int)this + 0x11) = param_1[0x11];
  *(undefined1 *)((int)this + 0x14) = param_1[0x12];
  *(undefined1 *)((int)this + 0x12) = param_1[0x13];
  *(undefined1 *)((int)this + 0x13) = param_1[0x14];
  *(undefined1 *)((int)this + 0x15) = param_1[0x15];
  *(undefined1 *)((int)this + 0x16) = param_1[0x16];
  *(undefined1 *)((int)this + 0x17) = param_1[0x17];
  *(undefined1 *)((int)this + 0x18) = param_1[0x18];
  return param_1 + 0x19;
}

