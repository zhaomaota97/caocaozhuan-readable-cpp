/* Ghidra pseudocode, not original source. Address: 00475e67 */

void __thiscall FUN_00475e67(void *this,int param_1)

{
  BOOL BVar1;
  
  BVar1 = IsWindow(*(HWND *)((int)this + 8));
  if (BVar1 != 0) {
    LockWindowUpdate(*(HWND *)((int)this + 8));
    FUN_00462b2c((void *)((int)this + 0x18),param_1);
    FUN_00462b2c((void *)((int)this + 0x4c),param_1);
    FUN_00462b2c((void *)((int)this + 0x80),param_1);
    FUN_0046305a((void *)((int)this + 0xb4),param_1);
    FUN_0046305a((void *)((int)this + 0xe0),param_1);
    LockWindowUpdate((HWND)0x0);
  }
  *(int *)((int)this + 0x10c) = param_1;
  return;
}

