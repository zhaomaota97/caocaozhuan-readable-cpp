/* Ghidra pseudocode, not original source. Address: 0046f2e7 */

void __thiscall FUN_0046f2e7(void *this,int param_1,uint param_2,undefined4 param_3)

{
  if (param_1 == 0x111) {
    EndDialog(*(HWND *)((int)this + 4),param_2 & 0xffff);
  }
  (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  return;
}

