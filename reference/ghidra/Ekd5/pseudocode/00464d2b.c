/* Ghidra pseudocode, not original source. Address: 00464d2b */

void __thiscall FUN_00464d2b(void *this,int param_1,int param_2)

{
  if (param_2 == 0) {
    *(undefined4 *)((int)this + 0x1c) = 0xffffffff;
  }
  else {
    *(int *)((int)this + 0x1c) = param_1;
  }
  (**(code **)(*(int *)this + 0x3c))(param_1);
  return;
}

