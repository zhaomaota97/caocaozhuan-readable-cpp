/* Ghidra pseudocode, not original source. Address: 004746ca */

BOOL __thiscall FUN_004746ca(void *this,int param_1)

{
  BOOL BVar1;
  
  BVar1 = FUN_00474777(this,param_1,0,0);
  if (BVar1 != 0) {
    *(undefined4 *)((int)this + 4) = 1;
  }
  return BVar1;
}

