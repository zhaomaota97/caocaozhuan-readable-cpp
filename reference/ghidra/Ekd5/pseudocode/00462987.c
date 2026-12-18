/* Ghidra pseudocode, not original source. Address: 00462987 */

int __thiscall FUN_00462987(void *this,int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_8;
  
  local_8 = 0;
  if (param_1 == 0x14) {
    local_8 = (**(code **)(*(int *)this + 8))(param_2);
  }
  if (local_8 == 0) {
    local_8 = (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  }
  return local_8;
}

