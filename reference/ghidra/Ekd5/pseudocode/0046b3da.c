/* Ghidra pseudocode, not original source. Address: 0046b3da */

void __thiscall FUN_0046b3da(void *this,undefined4 param_1)

{
  byte *pbVar1;
  int iVar2;
  
  pbVar1 = (byte *)FUN_00463f9c(this,param_1);
  iVar2 = (**(code **)(*(int *)this + 0x20))(param_1);
  if (iVar2 != 0) {
    FUN_00465392();
    FUN_0046b043(this,pbVar1);
  }
  return;
}

