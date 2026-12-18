/* Ghidra pseudocode, not original source. Address: 0041f480 */

undefined4 __thiscall FUN_0041f480(void *this,int param_1,uint param_2)

{
  undefined4 uVar1;
  
  if ((param_2 == DAT_00497ae0) && (param_1 == 1)) {
    *(undefined4 *)((int)this + 0x14) = 0;
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

