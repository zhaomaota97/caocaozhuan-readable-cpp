/* Ghidra pseudocode, not original source. Address: 00474a07 */

void __thiscall FUN_00474a07(void *this,int param_1,int param_2)

{
  if (param_2 == 0) {
    FUN_00474652(this);
    FUN_004746ca(this,param_1);
  }
  else if (param_2 == 0xff) {
    FUN_00474652(this);
  }
  else if (param_2 == 1) {
    FUN_0047467a(this,param_1,1);
  }
  else {
    FUN_004746ff(this,param_1,param_2);
  }
  return;
}

