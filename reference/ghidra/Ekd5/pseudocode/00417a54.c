/* Ghidra pseudocode, not original source. Address: 00417a54 */

undefined4 __thiscall FUN_00417a54(void *this,uint *param_1)

{
  undefined4 uVar1;
  int local_2c;
  short local_28 [8];
  undefined4 local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485129;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00403320(&local_14);
  local_8 = 0;
  FUN_00418f5c(&local_14,param_1,2);
  for (local_2c = 0; local_2c < 0x73; local_2c = local_2c + 1) {
    FUN_00419167(&local_14,(LPVOID)((int)this + local_2c * 0x40 + 0x2044),4);
    FUN_00419167(&local_14,(LPVOID)((int)this + local_2c * 0x40 + 0x2048),1);
    FUN_00419167(&local_14,(LPVOID)((int)this + local_2c * 0x40 + 0x2049),1);
    FUN_00419167(&local_14,(LPVOID)((int)this + local_2c * 0x40 + 0x204c),4);
    FUN_00419167(&local_14,(LPVOID)((int)this + local_2c * 0x40 + 0x2050),1);
    FUN_00419167(&local_14,(LPVOID)((int)this + local_2c * 0x40 + 0x2052),2);
    FUN_00419167(&local_14,(LPVOID)((int)this + local_2c * 0x40 + 0x2054),1);
    FUN_00419167(&local_14,(LPVOID)((int)this + local_2c * 0x40 + 0x2055),1);
  }
  FUN_00419167(&local_14,(LPVOID)((int)this + 0x3d10),0x181);
  FUN_00419167(&local_14,(LPVOID)((int)this + 0x3d0e),1);
  FUN_00419167(&local_14,(LPVOID)((int)this + 0x3d0f),1);
  FUN_00419167(&local_14,(LPVOID)((int)this + 0x3d04),8);
  for (local_2c = 0; local_2c < 0x800; local_2c = local_2c + 1) {
    FUN_00419167(&local_14,(LPVOID)((int)this + local_2c * 4 + 0x38),4);
  }
  FUN_00419167(&local_14,(LPVOID)((int)this + 0x2038),4);
  FUN_00419167(&local_14,(LPVOID)((int)this + 0x203c),4);
  local_18 = FUN_00419167(&local_14,local_28,10);
  local_18 = FUN_00410506(this,local_28);
  FUN_004192c5(&local_14);
  uVar1 = local_18;
  local_8 = 0xffffffff;
  FUN_00418f49(&local_14);
  ExceptionList = local_10;
  return uVar1;
}

