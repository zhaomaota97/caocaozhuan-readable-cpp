/* Ghidra pseudocode, not original source. Address: 0046b41f */

undefined4 __thiscall FUN_0046b41f(void *this,int param_1)

{
  byte *pbVar1;
  uint uVar2;
  undefined4 extraout_EDX;
  
  pbVar1 = (byte *)FUN_00463f9c(this,param_1);
  if ((-1 < param_1) &&
     (uVar2 = FUN_0040c7a9(&DAT_004a1140 + (uint)*pbVar1 * 0x19,
                           CONCAT31((int3)((uint)extraout_EDX >> 8),pbVar1[2])), uVar2 != 0xffff)) {
    return 1;
  }
  return 0;
}

