/* Ghidra pseudocode, not original source. Address: 0040dcce */

byte * __thiscall FUN_0040dcce(void *this,byte *param_1)

{
  byte *pbVar1;
  byte *pbVar2;
  uint local_8;
  
  pbVar1 = param_1 + 2;
  *(uint *)this = (uint)*param_1 + (uint)param_1[1] * 0x100;
  pbVar2 = param_1 + 3;
  param_1 = param_1 + 4;
  *(uint *)((int)this + 4) = (uint)*pbVar1 + (uint)*pbVar2 * 0x100;
  for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
    *(byte *)((int)this + local_8 + 8) = *param_1;
    param_1 = param_1 + 1;
  }
  for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
    *(byte *)((int)this + local_8 + 0x18) = *param_1;
    param_1 = param_1 + 1;
  }
  return param_1;
}

