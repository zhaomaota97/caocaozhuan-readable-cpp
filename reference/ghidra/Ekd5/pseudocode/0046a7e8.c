/* Ghidra pseudocode, not original source. Address: 0046a7e8 */

undefined4 __thiscall FUN_0046a7e8(void *this,undefined4 param_1,uint param_2)

{
  byte bVar1;
  int iVar2;
  
  if (((param_2 & 0xffff) != 0xffffffff) && (iVar2 = FUN_0046a77f((int)this), iVar2 != 0)) {
    bVar1 = FUN_00469b7e((int)this);
    (**(code **)(*(int *)this + 4))(bVar1);
    if (bVar1 < 3) {
      SetCapture(*(HWND *)((int)this + 4));
      return 1;
    }
    return 0;
  }
  return 0;
}

