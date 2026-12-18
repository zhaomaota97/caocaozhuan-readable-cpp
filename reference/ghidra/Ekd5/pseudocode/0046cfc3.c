/* Ghidra pseudocode, not original source. Address: 0046cfc3 */

int FUN_0046cfc3(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  int local_8;
  
  local_8 = (**(code **)(*(int *)*param_3 + 0x1c))(param_1,param_2,param_3[2]);
  if (param_3[1] != 0) {
    local_8 = -local_8;
  }
  return local_8;
}

