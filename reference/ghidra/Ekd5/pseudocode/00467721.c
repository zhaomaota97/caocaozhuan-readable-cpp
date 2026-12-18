/* Ghidra pseudocode, not original source. Address: 00467721 */

void __thiscall FUN_00467721(void *this,int param_1)

{
  byte *pbVar1;
  
  if (-1 < param_1) {
    pbVar1 = (byte *)FUN_00463f9c(this,param_1);
    FUN_0040bef7(*(HWND *)((int)this + 0xc),(uint)*pbVar1,pbVar1[2],pbVar1[3]);
  }
  return;
}

