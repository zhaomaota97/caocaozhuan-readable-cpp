/* Ghidra pseudocode, not original source. Address: 00449ef0 */

void __fastcall FUN_00449ef0(int param_1)

{
  byte bVar1;
  undefined1 *puVar2;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004855bc;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  FUN_0041fb35(local_114,(uint *)s_WEATHER_E5_0048bc00);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004aeb50,0x1c7e0,0,4);
  bVar1 = FUN_0044a1d4(param_1);
  FUN_0041fc89(local_114,(uint)bVar1,puVar2);
  FUN_004192c5(local_114);
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

