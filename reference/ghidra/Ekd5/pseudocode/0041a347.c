/* Ghidra pseudocode, not original source. Address: 0041a347 */

undefined4 FUN_0041a347(void)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  undefined4 local_290 [159];
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004851b2;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  bVar1 = FUN_0041c390(0x4b6930);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    FUN_0041c260(local_290);
    local_8 = 0;
    local_14 = FUN_0046efdc(local_290,0);
    if ((local_14 < 0) || (9 < local_14)) {
      local_8 = 0xffffffff;
      what((int)local_290);
      uVar2 = 0;
    }
    else {
      local_8 = 0xffffffff;
      what((int)local_290);
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0;
  }
  ExceptionList = local_10;
  return uVar2;
}

