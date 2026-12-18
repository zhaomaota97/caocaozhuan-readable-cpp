/* Ghidra pseudocode, not original source. Address: 00442e26 */

byte * __thiscall FUN_00442e26(void *this,byte *param_1)

{
  *(uint *)this = (uint)*param_1 + (uint)param_1[1] * 0x100;
  *(uint *)((int)this + 0x10) = (uint)param_1[2] + (uint)param_1[3] * 0x100;
  *(uint *)((int)this + 0x14) = (uint)param_1[4] + (uint)param_1[5] * 0x100;
  *(byte *)((int)this + 4) = param_1[6];
  *(byte *)((int)this + 5) = param_1[7];
  *(byte *)((int)this + 6) = param_1[8];
  *(byte *)((int)this + 7) = param_1[9];
  *(byte *)((int)this + 9) = param_1[10];
  *(byte *)((int)this + 10) = param_1[0xb];
  *(byte *)((int)this + 8) = param_1[0xc];
  *(byte *)((int)this + 0xb) = param_1[0xd];
  *(byte *)((int)this + 0xc) = param_1[0xe];
  *(byte *)((int)this + 0xd) = param_1[0xf];
  *(byte *)((int)this + 0xe) = param_1[0x10];
  *(byte *)((int)this + 0xf) = param_1[0x11];
  *(byte *)((int)this + 0x18) = param_1[0x12];
  *(byte *)((int)this + 0x19) = param_1[0x13];
  *(byte *)((int)this + 0x1a) = param_1[0x14];
  *(byte *)((int)this + 0x1b) = param_1[0x15];
  *(byte *)((int)this + 0x1c) = param_1[0x16];
  *(byte *)((int)this + 0x1d) = param_1[0x17];
  *(byte *)((int)this + 0x1e) = param_1[0x18];
  *(uint *)((int)this + 0x20) = (uint)param_1[0x19];
  return param_1 + 0x1a;
}

