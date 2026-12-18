/* Ghidra pseudocode, not original source. Address: 0040cc65 */

byte * __thiscall FUN_0040cc65(void *this,byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  uint local_c;
  
  *(uint *)((int)this + 0xc) = (uint)*param_1;
  *(uint *)((int)this + 0xc) = *(int *)((int)this + 0xc) + (uint)param_1[1] * 0x100;
  *(uint *)((int)this + 0xc) = *(int *)((int)this + 0xc) + (uint)param_1[2] * 0x10000;
  *(uint *)((int)this + 0xc) = *(int *)((int)this + 0xc) + (uint)param_1[3] * 0x1000000;
  *(byte *)((int)this + 5) = param_1[4];
  *(ushort *)this = (ushort)param_1[5] + (ushort)param_1[6] * 0x100;
  *(ushort *)((int)this + 2) = (ushort)param_1[7] + (ushort)param_1[8] * 0x100;
  *(byte *)((int)this + 4) = param_1[9];
  *(byte *)((int)this + 0x11) = param_1[10];
  *(byte *)((int)this + 6) = param_1[0xb];
  *(byte *)((int)this + 7) = param_1[0xc];
  *(byte *)((int)this + 8) = param_1[0xd];
  *(byte *)((int)this + 0x10) = param_1[0xe];
  *(byte *)((int)this + 0x27c) = param_1[0xf];
  param_1 = param_1 + 0x10;
  for (local_c = 0; local_c < 5; local_c = local_c + 1) {
    bVar1 = *param_1;
    pbVar2 = param_1 + 1;
    param_1 = param_1 + 2;
    *(uint *)((int)this + local_c * 4 + 0x280) = (uint)bVar1 + (uint)*pbVar2 * 0x100;
  }
  for (local_c = 0; local_c < 5; local_c = local_c + 1) {
    bVar1 = *param_1;
    pbVar2 = param_1 + 1;
    param_1 = param_1 + 2;
    *(uint *)((int)this + local_c * 4 + 0x294) = (uint)bVar1 + (uint)*pbVar2 * 0x100;
  }
  *(byte *)((int)this + 0x12) = *param_1;
  param_1 = param_1 + 1;
  for (local_c = 0; local_c < 200; local_c = local_c + 1) {
    *(byte *)((int)this + local_c * 3 + 0x13) = *param_1;
    *(byte *)((int)this + local_c * 3 + 0x14) = param_1[1];
    *(byte *)((int)this + local_c * 3 + 0x15) = param_1[2];
    param_1 = param_1 + 3;
  }
  for (local_c = 0; local_c < 0x11; local_c = local_c + 1) {
    *(byte *)((int)this + local_c + 0x26b) = *param_1;
    param_1 = param_1 + 1;
  }
  return param_1;
}

