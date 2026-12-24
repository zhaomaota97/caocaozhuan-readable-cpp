/* Ghidra pseudocode, not original source. Address: 10011e90 */


bool __cdecl FUN_10011e90(uint *param_1)

{
  int iVar1;
  uint local_c [2];
  
  FUN_10012600(*param_1);
  FUN_10012850(param_1[1]);
  local_c[0] = 0;
  local_c[1] = 0;
  iVar1 = FUN_10011e70(local_c);
  if ((iVar1 == 0) && (*param_1 == local_c[0])) {
    return param_1[1] != local_c[1];
  }
  return true;
}

