/* Ghidra pseudocode, not original source. Address: 0040cf6a */

undefined1 * __thiscall FUN_0040cf6a(void *this,undefined1 *param_1)

{
  uint local_8;
  
  *param_1 = (char)*(undefined4 *)((int)this + 0xc);
  param_1[1] = (char)((uint)*(undefined4 *)((int)this + 0xc) >> 8);
  param_1[2] = (char)((uint)*(undefined4 *)((int)this + 0xc) >> 0x10);
  param_1[3] = (char)((uint)*(undefined4 *)((int)this + 0xc) >> 0x18);
  param_1[4] = *(undefined1 *)((int)this + 5);
  param_1[5] = (char)*(undefined2 *)this;
  param_1[6] = (char)((ushort)*(undefined2 *)this >> 8);
  param_1[7] = (char)*(undefined2 *)((int)this + 2);
  param_1[8] = (char)((ushort)*(undefined2 *)((int)this + 2) >> 8);
  param_1[9] = *(undefined1 *)((int)this + 4);
  param_1[10] = *(undefined1 *)((int)this + 0x11);
  param_1[0xb] = *(undefined1 *)((int)this + 6);
  param_1[0xc] = *(undefined1 *)((int)this + 7);
  param_1[0xd] = *(undefined1 *)((int)this + 8);
  param_1[0xe] = *(undefined1 *)((int)this + 0x10);
  param_1[0xf] = *(undefined1 *)((int)this + 0x27c);
  param_1 = param_1 + 0x10;
  for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
    *param_1 = (char)*(undefined4 *)((int)this + local_8 * 4 + 0x280);
    param_1[1] = (char)((uint)*(undefined4 *)((int)this + local_8 * 4 + 0x280) >> 8);
    param_1 = param_1 + 2;
  }
  for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
    *param_1 = (char)*(undefined4 *)((int)this + local_8 * 4 + 0x294);
    param_1[1] = (char)((uint)*(undefined4 *)((int)this + local_8 * 4 + 0x294) >> 8);
    param_1 = param_1 + 2;
  }
  *param_1 = *(undefined1 *)((int)this + 0x12);
  param_1 = param_1 + 1;
  for (local_8 = 0; local_8 < 200; local_8 = local_8 + 1) {
    *param_1 = *(undefined1 *)((int)this + local_8 * 3 + 0x13);
    param_1[1] = *(undefined1 *)((int)this + local_8 * 3 + 0x14);
    param_1[2] = *(undefined1 *)((int)this + local_8 * 3 + 0x15);
    param_1 = param_1 + 3;
  }
  for (local_8 = 0; local_8 < 0x11; local_8 = local_8 + 1) {
    *param_1 = *(undefined1 *)((int)this + local_8 + 0x26b);
    param_1 = param_1 + 1;
  }
  return param_1;
}

