/* Ghidra pseudocode, not original source. Address: 0040af77 */

undefined1 __thiscall FUN_0040af77(void *this,byte param_1,int param_2)

{
  byte bVar1;
  undefined1 *puVar2;
  int local_118 [65];
  undefined1 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00484fef;
  local_10 = ExceptionList;
  local_14 = *(undefined1 *)this;
  ExceptionList = &local_10;
  if ((*(uint *)this != (uint)param_1) &&
     (ExceptionList = &local_10, *(uint *)this = (uint)param_1, *(int *)this < 4)) {
    FUN_004032b0(local_118);
    local_8 = 0;
    FUN_0041fb35(local_118,(uint *)s_LOGO_E5_0048baf0);
    puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004aeb50,0x1abc0,0,4);
    FUN_0041fc89(local_118,*(int *)this + 8,puVar2);
    FUN_004192c5(local_118);
    local_8 = 0xffffffff;
    FUN_004032d0(local_118);
  }
  if (param_2 != 0) {
    bVar1 = FUN_0041a284(0x6b);
    if (param_1 != bVar1) {
      FUN_0041a1b0(0x6b,param_1);
    }
  }
  ExceptionList = local_10;
  return local_14;
}

