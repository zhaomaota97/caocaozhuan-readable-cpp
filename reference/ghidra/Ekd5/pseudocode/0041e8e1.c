/* Ghidra pseudocode, not original source. Address: 0041e8e1 */

void __cdecl FUN_0041e8e1(byte *param_1,HGLOBAL param_2,uint param_3)

{
  byte *local_8;
  
  if (0xe3 < param_3) {
    param_3 = param_3 % 0xe4;
  }
  local_8 = &DAT_004ad0a8;
  if (param_3 == DAT_0048bad8) {
    DAT_00497a74 = 1;
  }
  else if (param_3 == DAT_0048badc) {
    local_8 = &DAT_004aab98;
    DAT_00497a74 = 0;
  }
  else if (DAT_00497a74 == 0) {
    FUN_0041e6e2(param_3,&DAT_004ad0a8);
    DAT_0048bad8 = param_3;
    DAT_00497a74 = 1;
  }
  else {
    local_8 = &DAT_004aab98;
    FUN_0041e6e2(param_3,&DAT_004aab98);
    DAT_0048badc = param_3;
    DAT_00497a74 = 0;
  }
  FUN_0041e8ba(param_1,param_2,local_8);
  return;
}

