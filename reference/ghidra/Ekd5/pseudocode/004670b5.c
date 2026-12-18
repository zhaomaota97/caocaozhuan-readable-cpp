/* Ghidra pseudocode, not original source. Address: 004670b5 */

void __thiscall FUN_004670b5(void *this,int param_1)

{
  LRESULT LVar1;
  int iVar2;
  int iVar3;
  
  FUN_00464599(this,param_1);
  LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x102c,*(WPARAM *)(param_1 + 8),2);
  iVar2 = FUN_00463f9c(this,*(undefined4 *)(param_1 + 8));
  if (LVar1 != 2) {
    iVar3 = (**(code **)(*(int *)this + 0x20))(*(undefined4 *)(param_1 + 8));
    if ((iVar3 != 0) && (*(char *)(iVar2 + 1) == -0x38)) {
      SetTextColor(*(HDC *)(param_1 + 0x18),0xff0000);
    }
  }
  return;
}

