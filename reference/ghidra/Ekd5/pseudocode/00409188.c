/* Ghidra pseudocode, not original source. Address: 00409188 */

byte * __thiscall FUN_00409188(void *this,byte *param_1)

{
  uint local_c;
  
  *(uint *)((int)this + 4) = (uint)*param_1 + (uint)param_1[1] * 0x100;
  *(byte *)((int)this + 2) = param_1[2];
  *(byte *)((int)this + 0x2a) = param_1[3];
  *(byte *)((int)this + 0x15) = param_1[4];
  *(byte *)((int)this + 0x16) = param_1[5];
  *(byte *)((int)this + 0x17) = param_1[6];
  *(byte *)((int)this + 0x18) = param_1[7];
  *(byte *)((int)this + 0x19) = param_1[8];
  *(byte *)((int)this + 0x21) = param_1[9];
  *(byte *)((int)this + 0x22) = param_1[10];
  *(byte *)((int)this + 0x23) = param_1[0xb];
  *(byte *)((int)this + 0x24) = param_1[0xc];
  *(byte *)((int)this + 0x25) = param_1[0xd];
  *(uint *)((int)this + 0x1c) = (uint)param_1[0xe] + (uint)param_1[0xf] * 0x100;
  *(byte *)((int)this + 0x20) = param_1[0x10];
  *(byte *)((int)this + 0x2b) = param_1[0x11];
  *(byte *)((int)this + 0x2c) = param_1[0x12];
  *(byte *)((int)this + 0x2d) = param_1[0x13];
  param_1 = param_1 + 0x14;
  for (local_c = 0; local_c < 3; local_c = local_c + 1) {
    *(byte *)((int)this + local_c * 3 + 0x2e) = *param_1;
    *(byte *)((int)this + local_c * 3 + 0x2f) = param_1[1];
    *(byte *)((int)this + local_c * 3 + 0x30) = param_1[2];
    param_1 = param_1 + 3;
  }
  *(byte *)((int)this + 0x27) = *param_1;
  *(byte *)((int)this + 0x28) = param_1[1];
  *(byte *)((int)this + 0x29) = param_1[2];
  return param_1 + 3;
}

