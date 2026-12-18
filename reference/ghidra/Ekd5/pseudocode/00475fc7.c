/* Ghidra pseudocode, not original source. Address: 00475fc7 */

void __thiscall FUN_00475fc7(void *this,int param_1)

{
  BOOL BVar1;
  
  BVar1 = IsWindow(*(HWND *)((int)this + 8));
  if (BVar1 != 0) {
    if (param_1 == 0) {
      FUN_00462e1a((int)this + 0x18);
    }
    else if (param_1 == 1) {
      FUN_00462e1a((int)this + 0x4c);
    }
    else if (param_1 == 2) {
      FUN_00462e1a((int)this + 0x80);
    }
  }
  return;
}

