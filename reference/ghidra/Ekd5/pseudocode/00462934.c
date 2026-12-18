/* Ghidra pseudocode, not original source. Address: 00462934 */

undefined4 FUN_00462934(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *local_c;
  undefined4 local_8;
  
  FUN_00462650(DAT_004b68cc,param_1,&local_c);
  local_8 = (**(code **)*local_c)(param_2,param_3,param_4);
  if (param_2 == 2) {
    FUN_004628be((int)local_c);
    local_c[2] = 0;
  }
  return local_8;
}

