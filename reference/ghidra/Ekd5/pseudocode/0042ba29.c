/* Ghidra pseudocode, not original source. Address: 0042ba29 */

void FUN_0042ba29(void)

{
  LPVOID pvVar1;
  DWORD DVar2;
  int local_11c [65];
  undefined4 local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048530b;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_11c);
  local_8 = 0;
  FUN_00403320(&local_14);
  local_8._0_1_ = 1;
  local_18 = FUN_00418f5c(&local_14,(uint *)s_MARK_E5_0048bb30,0);
  DVar2 = 0x1c7e0;
  pvVar1 = (LPVOID)FUN_0040e090(&DAT_004aeb50);
  local_18 = FUN_00419184(&local_14,0,pvVar1,DVar2);
  FUN_004192c5(&local_14);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00418f49(&local_14);
  local_8 = 0xffffffff;
  FUN_004032d0(local_11c);
  ExceptionList = local_10;
  return;
}

