/* Ghidra pseudocode, not original source. Address: 00408f2e */

undefined1 * __thiscall FUN_00408f2e(void *this,undefined1 *param_1)

{
  uint local_8;
  
  *param_1 = (char)*(undefined4 *)((int)this + 4);
  param_1[1] = (char)((uint)*(undefined4 *)((int)this + 4) >> 8);
  param_1[2] = *(undefined1 *)((int)this + 2);
  param_1[3] = *(undefined1 *)((int)this + 0x2a);
  param_1[4] = *(undefined1 *)((int)this + 0x15);
  param_1[5] = *(undefined1 *)((int)this + 0x16);
  param_1[6] = *(undefined1 *)((int)this + 0x17);
  param_1[7] = *(undefined1 *)((int)this + 0x18);
  param_1[8] = *(undefined1 *)((int)this + 0x19);
  param_1[9] = *(undefined1 *)((int)this + 0x21);
  param_1[10] = *(undefined1 *)((int)this + 0x22);
  param_1[0xb] = *(undefined1 *)((int)this + 0x23);
  param_1[0xc] = *(undefined1 *)((int)this + 0x24);
  param_1[0xd] = *(undefined1 *)((int)this + 0x25);
  param_1[0xe] = (char)*(undefined4 *)((int)this + 0x1c);
  param_1[0xf] = (char)((uint)*(undefined4 *)((int)this + 0x1c) >> 8);
  param_1[0x10] = *(undefined1 *)((int)this + 0x20);
  param_1[0x11] = *(undefined1 *)((int)this + 0x2b);
  param_1[0x12] = *(undefined1 *)((int)this + 0x2c);
  param_1[0x13] = *(undefined1 *)((int)this + 0x2d);
  param_1 = param_1 + 0x14;
  for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
    *param_1 = *(undefined1 *)((int)this + local_8 * 3 + 0x2e);
    param_1[1] = *(undefined1 *)((int)this + local_8 * 3 + 0x2f);
    param_1[2] = *(undefined1 *)((int)this + local_8 * 3 + 0x30);
    param_1 = param_1 + 3;
  }
  *param_1 = *(undefined1 *)((int)this + 0x27);
  param_1[1] = *(undefined1 *)((int)this + 0x28);
  param_1[2] = *(undefined1 *)((int)this + 0x29);
  return param_1 + 3;
}

