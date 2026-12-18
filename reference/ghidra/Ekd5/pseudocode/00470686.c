/* Ghidra pseudocode, not original source. Address: 00470686 */

void __thiscall FUN_00470686(void *this,int param_1,uint param_2,uint param_3)

{
  if (param_1 == 5) {
    if ((param_2 == 2) || (param_2 == 0)) {
      (**(code **)(*(int *)this + 0x2c))(param_3 & 0xffff,param_3 >> 0x10);
    }
  }
  else if (param_1 == 0x115) {
    (**(code **)(*(int *)this + 0x30))(param_2 & 0xffff,param_2 >> 0x10);
  }
  else if (param_1 == 0x214) {
    (**(code **)(*(int *)this + 0x28))(param_2,param_3);
    return;
  }
  (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  return;
}

