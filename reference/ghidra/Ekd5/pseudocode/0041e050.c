/* Ghidra pseudocode, not original source. Address: 0041e050 */

void __cdecl FUN_0041e050(uint param_1,char param_2)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  int local_11c;
  int local_118 [65];
  byte *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048526c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_118);
  local_8 = 0;
  FUN_0047d1ca(7);
  if (param_2 == '\0') {
    bVar1 = FUN_0041fb35(local_118,(uint *)s_PMPALET_E5_0048bb20);
    if (CONCAT31(extraout_var,bVar1) == 0) {
      local_8 = 0xffffffff;
      FUN_004032d0(local_118);
      ExceptionList = local_10;
      return;
    }
  }
  else if (param_2 == '\x01') {
    bVar1 = FUN_0041fb35(local_118,(uint *)s_SPALET_E5_0048bb10);
    if (CONCAT31(extraout_var_00,bVar1) == 0) {
      local_8 = 0xffffffff;
      FUN_004032d0(local_118);
      ExceptionList = local_10;
      return;
    }
  }
  else {
    if (param_2 != '\x02') {
      local_8 = 0xffffffff;
      FUN_004032d0(local_118);
      ExceptionList = local_10;
      return;
    }
    bVar1 = FUN_0041fb35(local_118,(uint *)s_LOGO_P_E5_0048baf8);
    if (CONCAT31(extraout_var_01,bVar1) == 0) {
      local_8 = 0xffffffff;
      FUN_004032d0(local_118);
      ExceptionList = local_10;
      return;
    }
  }
  FUN_0041fc89(local_118,param_1 & 0xffff,&DAT_00497770);
  FUN_004192c5(local_118);
  local_14 = &DAT_00497770;
  for (local_11c = 0; local_11c < 0x300; local_11c = local_11c + 1) {
    *local_14 = *local_14 >> 4;
    local_14 = local_14 + 1;
  }
  FUN_0042fcc6(0x497770);
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

