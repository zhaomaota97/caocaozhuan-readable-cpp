/* Ghidra pseudocode, not original source. Address: 0040dc23 */

void __thiscall FUN_0040dc23(void *this,uint param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = FUN_0040e1d0((int)this);
  if (uVar1 < param_1) {
    param_1 = 0;
  }
  else {
    iVar2 = FUN_0040e1d0((int)this);
    param_1 = iVar2 - param_1;
  }
  FUN_0040e1a0(this,param_1);
  return;
}

