/* Ghidra pseudocode, not original source. Address: 0046d9a4 */

uint __cdecl FUN_0046d9a4(HWND param_1,undefined4 param_2,ushort *param_3,int param_4)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined4 local_94 [16];
  undefined4 local_54 [11];
  tagRECT local_28;
  undefined *local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485952;
  local_10 = ExceptionList;
  local_14 = 0;
  ExceptionList = &local_10;
  bVar1 = FUN_0040b922();
  if ((CONCAT31(extraout_var,bVar1) == 0) &&
     (bVar1 = FUN_0041a0a4((int *)&DAT_00496f38), CONCAT31(extraout_var_00,bVar1) == 0)) {
    if (param_4 == 0) {
      FUN_00472ed0(local_54);
      local_8 = 0;
      GetWindowRect(param_1,&local_28);
      FUN_0046d3d2(local_54,param_1,param_2);
      FUN_0046d43a(param_3);
      FUN_0046d4d7((int)local_54);
      FUN_0046d3f9((int)local_54);
      local_8 = 0xffffffff;
      FUN_0040df90((int)local_54);
    }
    else {
      FUN_00472e90(local_94);
      local_8 = 1;
      if (param_4 == 1) {
        local_14 = FUN_0046dc1c(local_94,0x15a,param_1,param_3,1);
      }
      else if (param_4 == 2) {
        local_14 = FUN_0046dc1c(local_94,0x15a,param_1,param_3,0);
      }
      local_8 = 0xffffffff;
      ~<>((int)local_94);
    }
  }
  else if (param_4 == 0) {
    FUN_00474b78(param_1,param_3,0,1);
  }
  else {
    if (param_4 == 1) {
      local_18 = &DAT_00486e78;
    }
    else if (param_4 == 2) {
      local_18 = &DAT_00486e80;
    }
    bVar1 = FUN_00474b0f(param_1,param_3,local_18,1);
    local_14 = CONCAT31(extraout_var_01,bVar1);
  }
  ExceptionList = local_10;
  return local_14;
}

