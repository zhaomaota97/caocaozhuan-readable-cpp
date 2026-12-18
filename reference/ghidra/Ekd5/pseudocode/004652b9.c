/* Ghidra pseudocode, not original source. Address: 004652b9 */

void __thiscall FUN_004652b9(void *this,UINT param_1,WPARAM param_2,LPARAM param_3)

{
  uint uVar1;
  HWND pHVar2;
  int iVar3;
  undefined4 uVar4;
  HWND local_8;
  
  local_8 = *(HWND *)((int)this + 0xc);
  while (uVar1 = GetWindowLongA(local_8,-0x10), (uVar1 & 0x40000000) == 0x40000000) {
    local_8 = GetParent(local_8);
  }
  pHVar2 = GetActiveWindow();
  if ((pHVar2 == local_8) && (iVar3 = FUN_00463ecd((int)this), iVar3 != 0)) {
    uVar4 = (**(code **)(*(int *)this + 0x10))();
    FUN_00463e67((int)this);
    if (param_1 == 0x202) {
      iVar3 = (**(code **)(*(int *)this + 0x20))(uVar4);
      if (iVar3 != 0) {
        (**(code **)(*(int *)this + 0x34))(uVar4);
      }
    }
    else if (param_1 == 0x205) {
      (**(code **)(*(int *)this + 0x38))(uVar4);
    }
    FUN_00463e95(this);
  }
  else {
    SendMessageA(local_8,param_1,param_2,param_3);
  }
  return;
}

