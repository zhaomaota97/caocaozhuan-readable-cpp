/* Ghidra pseudocode, not original source. Address: 0046e3c8 */

LRESULT __thiscall FUN_0046e3c8(void *this,uint param_1,uint param_2,uint param_3)

{
  int *piVar1;
  HWND pHVar2;
  LRESULT LVar3;
  HWND local_c;
  
  if (param_1 < 0xa6) {
    if (param_1 != 0xa5) {
      if (param_1 == 0x20) {
        if (param_3 >> 0x10 == 0x204) {
          SendMessageA(*(HWND *)((int)this + 0x10),0x20,param_2,param_3);
          return 0;
        }
        if (param_3 >> 0x10 == 0x205) {
          LVar3 = SendMessageA(*(HWND *)((int)this + 0x10),0x111,2,0);
          return LVar3;
        }
      }
      else if (param_1 == 0x21) {
        local_c = *(HWND *)((int)this + 0x10);
        while (piVar1 = FUN_0046e7e6((int)local_c), piVar1 != (int *)0x0) {
          local_c = (HWND)FUN_00472c90((int)piVar1);
        }
        pHVar2 = GetActiveWindow();
        if (local_c != pHVar2) {
          SetActiveWindow(local_c);
        }
        return 4;
      }
      goto LAB_0046e506;
    }
  }
  else {
    if (param_1 == 0x111) {
      if ((param_2 & 0xffff) == 2) {
        LVar3 = SendMessageA(*(HWND *)((int)this + 0x10),0x111,2,0);
        return LVar3;
      }
      goto LAB_0046e506;
    }
    if (param_1 != 0x205) goto LAB_0046e506;
  }
  SendMessageA(*(HWND *)((int)this + 0x10),param_1,param_2,param_3);
LAB_0046e506:
  LVar3 = (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  return LVar3;
}

