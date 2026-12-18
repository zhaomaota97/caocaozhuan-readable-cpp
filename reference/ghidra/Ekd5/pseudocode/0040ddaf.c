/* Ghidra pseudocode, not original source. Address: 0040ddaf */

undefined1 * __thiscall FUN_0040ddaf(void *this,undefined1 *param_1)

{
  uint local_c;
  undefined1 *local_8;
  
  local_8 = this;
  for (local_c = 0; local_c < 10; local_c = local_c + 1) {
    *local_8 = *param_1;
    local_8 = local_8 + 1;
    param_1 = param_1 + 1;
  }
  *local_8 = 0;
  *(undefined1 *)((int)this + 0xf) = param_1[1];
  *(undefined1 *)((int)this + 0xb) = param_1[2];
  *(undefined1 *)((int)this + 0xc) = param_1[3];
  *(undefined1 *)((int)this + 0xd) = param_1[4];
  *(undefined1 *)((int)this + 0xe) = param_1[5];
  *(undefined1 *)((int)this + 0x10) = param_1[6];
  param_1 = param_1 + 7;
  for (local_c = 0; local_c < 0x35; local_c = local_c + 1) {
    *(undefined1 *)((int)this + local_c + 0x11) = *param_1;
    param_1 = param_1 + 1;
  }
  return param_1;
}

