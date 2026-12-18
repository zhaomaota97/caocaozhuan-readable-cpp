/* Ghidra pseudocode, not original source. Address: 0046b742 */

undefined4 __thiscall FUN_0046b742(void *this,int param_1)

{
  byte *pbVar1;
  uint uVar2;
  
  pbVar1 = (byte *)FUN_00463f9c(this,param_1);
  if ((-1 < param_1) &&
     (uVar2 = FUN_0040c7a9(&DAT_004a1140 + (uint)*pbVar1 * 0x19,0), uVar2 != 0xffff)) {
    return 1;
  }
  return 0;
}

