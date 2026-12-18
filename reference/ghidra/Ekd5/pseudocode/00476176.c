/* Ghidra pseudocode, not original source. Address: 00476176 */

void __thiscall FUN_00476176(void *this,int param_1)

{
  BOOL BVar1;
  
  BVar1 = IsWindow(*(HWND *)((int)this + 8));
  if (BVar1 != 0) {
    LockWindowUpdate(*(HWND *)((int)this + 8));
    FUN_00462b2c((void *)((int)this + 0x18),param_1);
    FUN_00462b2c((void *)((int)this + 0x4c),param_1);
    FUN_00462b2c((void *)((int)this + 0x80),param_1);
    LockWindowUpdate((HWND)0x0);
  }
  return;
}

