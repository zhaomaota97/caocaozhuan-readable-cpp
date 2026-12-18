/* Ghidra pseudocode, not original source. Address: 0044fa1f */

undefined2 * __cdecl FUN_0044fa1f(undefined2 *param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 local_8;
  
  FUN_0045f710(&local_8);
  iVar1 = FUN_00451a93(0x4b4250);
  local_8 = CONCAT31(local_8._1_3_,(char)param_2 - (char)(iVar1 / 0x30));
  iVar1 = FUN_00451aa4(0x4b4250);
  local_8._0_2_ = CONCAT11((char)((uint)param_2 >> 8) - (char)(iVar1 / 0x30),(undefined1)local_8);
  *param_1 = (undefined2)local_8;
  return param_1;
}

