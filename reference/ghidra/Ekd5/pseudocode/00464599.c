/* Ghidra pseudocode, not original source. Address: 00464599 */

void __thiscall FUN_00464599(void *this,int param_1)

{
  LRESULT LVar1;
  int iVar2;
  
  LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x102c,*(WPARAM *)(param_1 + 8),2);
  if (LVar1 == 2) {
    iVar2 = (**(code **)(*(int *)this + 0x20))(*(undefined4 *)(param_1 + 8));
    if (iVar2 == 0) {
      SetTextColor(*(HDC *)(param_1 + 0x18),0x1000018);
      *(undefined4 *)((int)this + 0x3c) = 0x1000014;
    }
    else {
      SetTextColor(*(HDC *)(param_1 + 0x18),0xffffff);
      *(undefined4 *)((int)this + 0x3c) = *(undefined4 *)((int)this + 0x38);
    }
  }
  else {
    iVar2 = (**(code **)(*(int *)this + 0x20))(*(undefined4 *)(param_1 + 8));
    if (iVar2 == 0) {
      SetTextColor(*(HDC *)(param_1 + 0x18),0x1000018);
    }
    else {
      SetTextColor(*(HDC *)(param_1 + 0x18),
                   *(COLORREF *)((int)this + (*(uint *)(param_1 + 8) % 2) * 4 + 0x30));
    }
    *(undefined4 *)((int)this + 0x3c) =
         *(undefined4 *)((int)this + (*(uint *)(param_1 + 8) % 2) * 4 + 0x28);
  }
  FUN_004646af(this,*(undefined4 *)(param_1 + 0x18),*(int *)(param_1 + 8),*(int *)((int)this + 0x3c)
              );
  return;
}

