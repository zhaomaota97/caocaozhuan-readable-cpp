/* Ghidra pseudocode, not original source. Address: 00468834 */

void __thiscall FUN_00468834(void *this,int param_1)

{
  byte *pbVar1;
  int iVar2;
  
  if (-1 < param_1) {
    pbVar1 = (byte *)FUN_00463f9c(this,param_1);
    iVar2 = FUN_004684cc(this,pbVar1);
    if (iVar2 != 0) {
      FUN_00468d7e(*(void **)((int)this + 0x50),pbVar1);
    }
  }
  return;
}

