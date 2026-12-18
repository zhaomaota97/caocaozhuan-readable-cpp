/* Ghidra pseudocode, not original source. Address: 00468bd1 */

void __thiscall FUN_00468bd1(void *this,int param_1)

{
  byte *pbVar1;
  
  if (-1 < param_1) {
    FUN_00465392();
    pbVar1 = (byte *)FUN_00463f9c(this,param_1);
    FUN_004688eb(this,pbVar1);
  }
  return;
}

