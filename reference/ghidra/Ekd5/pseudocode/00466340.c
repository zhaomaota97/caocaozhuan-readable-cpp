/* Ghidra pseudocode, not original source. Address: 00466340 */

void __thiscall FUN_00466340(void *this,int param_1)

{
  int iVar1;
  INT_PTR nResult;
  
  if (-1 < param_1) {
    iVar1 = (**(code **)(*(int *)this + 0x20))(param_1);
    if (iVar1 != 0) {
      FUN_00465392();
      nResult = FUN_00463f9c(this,param_1);
      EndDialog(*(HWND *)((int)this + 0xc),nResult);
    }
  }
  return;
}

