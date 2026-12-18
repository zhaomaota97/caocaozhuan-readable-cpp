/* Ghidra pseudocode, not original source. Address: 0041b51e */

undefined4 __cdecl FUN_0041b51e(uint *param_1,int param_2,undefined1 *param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  int iVar2;
  undefined4 uVar3;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485217;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  bVar1 = FUN_0041fb35(local_114,param_1);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    local_8 = 0xffffffff;
    FUN_004032d0(local_114);
    uVar3 = 0;
  }
  else {
    iVar2 = FUN_0041c350(local_114,param_2,param_3);
    if (iVar2 == 0) {
      FUN_004192c5(local_114);
      local_8 = 0xffffffff;
      FUN_004032d0(local_114);
      uVar3 = 0;
    }
    else {
      FUN_004192c5(local_114);
      local_8 = 0xffffffff;
      FUN_004032d0(local_114);
      uVar3 = 1;
    }
  }
  ExceptionList = local_10;
  return uVar3;
}

