/* Ghidra pseudocode, not original source. Address: 00468c09 */

undefined4 __thiscall FUN_00468c09(void *this,int param_1)

{
  byte *pbVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  if (-1 < param_1) {
    pbVar1 = (byte *)FUN_00463f9c(this,param_1);
    iVar2 = FUN_00467146(this,param_1);
    if (iVar2 != 0) {
      uVar3 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*pbVar1 * 0x19));
      uVar4 = FUN_0040e1d0(0x4b0770);
      if (uVar3 <= uVar4) {
        return 1;
      }
    }
  }
  return 0;
}

