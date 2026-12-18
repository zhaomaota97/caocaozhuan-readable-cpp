/* Ghidra pseudocode, not original source. Address: 00465839 */

void FUN_00465839(int param_1)

{
  undefined4 uVar1;
  void *this;
  CMiniDockFrameWnd local_204c [8240];
  undefined4 uStackY_1c;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048584e;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00481160();
  if (-1 < param_1) {
    FUN_00472960((undefined4 *)local_204c);
    local_8 = 0;
    uVar1 = FUN_00463f9c(this,param_1);
    uStackY_1c = 0x46589e;
    FUN_0047008d(local_204c,*(HWND *)((int)this + 0xc),(byte)uVar1);
    local_8 = 0xffffffff;
    CMiniDockFrameWnd::~CMiniDockFrameWnd(local_204c);
  }
  ExceptionList = local_10;
  return;
}

