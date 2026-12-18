/* Ghidra pseudocode, not original source. Address: 0044f153 */

undefined1 * __thiscall FUN_0044f153(void *this,undefined1 *param_1)

{
  byte bVar1;
  
  *param_1 = *(undefined1 *)this;
  param_1[1] = *(undefined1 *)((int)this + 1);
  param_1[2] = *(undefined1 *)((int)this + 2);
  param_1[3] = *(undefined1 *)((int)this + 3);
  param_1[4] = *(undefined1 *)((int)this + 8);
  param_1[5] = *(undefined1 *)((int)this + 0xc);
  param_1[6] = *(undefined1 *)((int)this + 0xd);
  param_1[7] = *(undefined1 *)((int)this + 0xe);
  param_1[8] = *(undefined1 *)((int)this + 0xf);
  param_1[9] = *(undefined1 *)((int)this + 0x11);
  param_1[10] = *(undefined1 *)((int)this + 4);
  param_1[0xb] = *(undefined1 *)((int)this + 5);
  param_1[0xc] = *(undefined1 *)((int)this + 0x500);
  param_1[0xd] = *(undefined1 *)((int)this + 0x504);
  param_1[0xe] = (char)*(undefined4 *)((int)this + 0x4fc);
  param_1[0xf] = (char)((uint)*(undefined4 *)((int)this + 0x4fc) >> 8);
  param_1 = param_1 + 0x10;
  for (bVar1 = 0; bVar1 < 0xfa; bVar1 = bVar1 + 1) {
    *param_1 = *(undefined1 *)((int)this + (uint)bVar1 * 5 + 0x19);
    param_1[1] = *(undefined1 *)((int)this + (uint)bVar1 * 5 + 0x1a);
    param_1[2] = *(undefined1 *)((int)this + (uint)bVar1 * 5 + 0x1b);
    param_1[3] = *(undefined1 *)((int)this + (uint)bVar1 * 5 + 0x1c);
    param_1[4] = *(undefined1 *)((int)this + (uint)bVar1 * 5 + 0x1d);
    param_1 = param_1 + 5;
  }
  return param_1;
}

