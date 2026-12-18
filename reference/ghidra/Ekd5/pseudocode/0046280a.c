/* Ghidra pseudocode, not original source. Address: 0046280a */

void __thiscall FUN_0046280a(void *this,undefined4 param_1)

{
  undefined4 *puVar1;
  LONG LVar2;
  undefined4 *local_20;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004857f3;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  if (DAT_004b68cc == (undefined4 *)0x0) {
    ExceptionList = &local_10;
    puVar1 = (undefined4 *)FUN_00480fe0(4);
    local_8 = 0;
    if (puVar1 == (undefined4 *)0x0) {
      local_20 = (undefined4 *)0x0;
    }
    else {
      local_20 = FUN_0040b8c0(puVar1);
    }
    DAT_004b68cc = local_20;
  }
  local_8 = 0xffffffff;
  *(undefined4 *)((int)this + 8) = param_1;
  LVar2 = SetWindowLongA(*(HWND *)((int)this + 8),-4,0x462934);
  *(LONG *)((int)this + 4) = LVar2;
  FUN_0046254d(DAT_004b68cc,*(int *)((int)this + 8),this);
  ExceptionList = local_10;
  return;
}

