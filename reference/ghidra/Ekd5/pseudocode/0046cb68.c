/* Ghidra pseudocode, not original source. Address: 0046cb68 */

int __thiscall FUN_0046cb68(void *this,uint param_1,uint param_2,uint param_3)

{
  int iVar1;
  int local_8;
  
  if (param_3 == 0xffffffff) {
    local_8 = param_1 - param_2;
  }
  else {
    local_8 = (**(code **)(*(int *)this + 0x54))(param_3,param_2 & 0xff);
    iVar1 = (**(code **)(*(int *)this + 0x54))(param_3 & 0xff,param_1 & 0xff);
    local_8 = local_8 - iVar1;
  }
  return local_8;
}

