/* Ghidra pseudocode, not original source. Address: 00462f3d */

void __thiscall FUN_00462f3d(void *this,int param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 == 2) {
    FUN_00462af9((int)this);
  }
  (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  return;
}

