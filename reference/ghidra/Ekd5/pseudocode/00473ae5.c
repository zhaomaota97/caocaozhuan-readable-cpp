/* Ghidra pseudocode, not original source. Address: 00473ae5 */

void __thiscall FUN_00473ae5(void *this,byte param_1)

{
  int iVar1;
  int local_8;
  
  local_8 = *(int *)((int)this + 4);
  if (param_1 == 0) {
    iVar1 = FUN_00474290((int)this);
    local_8 = local_8 + iVar1;
  }
  else if ((2 < param_1) && (param_1 < 5)) {
    local_8 = local_8 + -0x10 + *(int *)((int)this + 8);
  }
  FUN_0047cae3(0);
  FUN_0041e5db();
  FUN_0047d1f1(4,0x12,0);
  FUN_0047dbc3(*(int *)this,local_8,*(int *)this + 0x10,local_8 + 0x10,0);
  FUN_0047d1f1(4,0x1f,0);
  FUN_0047dbc3(*(int *)this + 2,local_8 + 2,*(int *)this + 0x10,local_8 + 0x10,0);
  FUN_0047d1f1(4,0x18,0);
  FUN_0047dbc3(*(int *)this + 2,local_8 + 2,*(int *)this + 0xe,local_8 + 0xe,0);
  FUN_0041e5f6();
  return;
}

