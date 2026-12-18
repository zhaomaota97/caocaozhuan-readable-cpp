/* Ghidra pseudocode, not original source. Address: 00442bf6 */

undefined1 * __thiscall FUN_00442bf6(void *this,undefined1 *param_1)

{
  *param_1 = (char)*(undefined4 *)this;
  param_1[1] = (char)((uint)*(undefined4 *)this >> 8);
  param_1[2] = (char)*(undefined4 *)((int)this + 0x10);
  param_1[3] = (char)((uint)*(undefined4 *)((int)this + 0x10) >> 8);
  param_1[4] = (char)*(undefined4 *)((int)this + 0x14);
  param_1[5] = (char)((uint)*(undefined4 *)((int)this + 0x14) >> 8);
  param_1[6] = *(undefined1 *)((int)this + 4);
  param_1[7] = *(undefined1 *)((int)this + 5);
  param_1[8] = *(undefined1 *)((int)this + 6);
  param_1[9] = *(undefined1 *)((int)this + 7);
  param_1[10] = *(undefined1 *)((int)this + 9);
  param_1[0xb] = *(undefined1 *)((int)this + 10);
  param_1[0xc] = *(undefined1 *)((int)this + 8);
  param_1[0xd] = *(undefined1 *)((int)this + 0xb);
  param_1[0xe] = *(undefined1 *)((int)this + 0xc);
  param_1[0xf] = *(undefined1 *)((int)this + 0xd);
  param_1[0x10] = *(undefined1 *)((int)this + 0xe);
  param_1[0x11] = *(undefined1 *)((int)this + 0xf);
  param_1[0x12] = *(undefined1 *)((int)this + 0x18);
  param_1[0x13] = *(undefined1 *)((int)this + 0x19);
  param_1[0x14] = *(undefined1 *)((int)this + 0x1a);
  param_1[0x15] = *(undefined1 *)((int)this + 0x1b);
  param_1[0x16] = *(undefined1 *)((int)this + 0x1c);
  param_1[0x17] = *(undefined1 *)((int)this + 0x1d);
  param_1[0x18] = *(undefined1 *)((int)this + 0x1e);
  param_1[0x19] = *(undefined1 *)((int)this + 0x20);
  return param_1 + 0x1a;
}

