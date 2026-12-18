/* Ghidra pseudocode, not original source. Address: 0047c66b */

undefined4 FUN_0047c66b(void)

{
  int iVar1;
  undefined4 uVar2;
  int local_1c;
  uint *local_18;
  LPVOID local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485dc9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00403320(&local_1c);
  local_8 = 0;
  local_18 = (uint *)FUN_0047c534(0x4b7558);
  local_14 = (LPVOID)FUN_0047c556(0x4b7558);
  iVar1 = FUN_00418f5c(&local_1c,local_18,0);
  if (iVar1 == 0) {
    local_8 = 0xffffffff;
    FUN_00418f49(&local_1c);
    uVar2 = 0;
  }
  else {
    iVar1 = FUN_00419167(&local_1c,local_14,0x384000);
    if (iVar1 == 0) {
      FUN_004192c5(&local_1c);
      local_8 = 0xffffffff;
      FUN_00418f49(&local_1c);
      uVar2 = 0;
    }
    else {
      FUN_004192c5(&local_1c);
      FUN_0047c5a9();
      local_8 = 0xffffffff;
      FUN_00418f49(&local_1c);
      uVar2 = 1;
    }
  }
  ExceptionList = local_10;
  return uVar2;
}

