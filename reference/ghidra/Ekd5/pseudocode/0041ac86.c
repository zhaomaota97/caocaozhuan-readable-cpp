/* Ghidra pseudocode, not original source. Address: 0041ac86 */

void __thiscall FUN_0041ac86(void *this,uint param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)(*(int *)this + 0x20))(param_1);
  if (iVar1 != 0) {
    if (*(int *)((int)this + 0x26c) == 0) {
      FUN_00465392();
      iVar1 = FUN_0041ad06(this,param_1);
      if (iVar1 != 0) {
        EndDialog(*(HWND *)((int)this + 0xc),param_1);
      }
    }
    else {
      FUN_00465392();
      iVar1 = FUN_0041b16a(this,param_1);
      if (iVar1 != 0) {
        EndDialog(*(HWND *)((int)this + 0xc),param_1);
      }
    }
  }
  return;
}

