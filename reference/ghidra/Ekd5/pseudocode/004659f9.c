/* Ghidra pseudocode, not original source. Address: 004659f9 */

undefined4 __thiscall FUN_004659f9(void *this,int param_1)

{
  uint uVar1;
  uint uVar2;
  
  if (-1 < param_1) {
    uVar1 = FUN_00466446(this,param_1);
    uVar2 = FUN_00472840(*(int *)((int)this + 0x50));
    if (uVar1 <= uVar2) {
      return 1;
    }
  }
  return 0;
}

