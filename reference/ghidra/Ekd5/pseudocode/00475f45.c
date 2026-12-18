/* Ghidra pseudocode, not original source. Address: 00475f45 */

void __fastcall FUN_00475f45(int param_1)

{
  BOOL BVar1;
  
  BVar1 = IsWindow(*(HWND *)(param_1 + 8));
  if (BVar1 != 0) {
    LockWindowUpdate(*(HWND *)(param_1 + 8));
  }
  FUN_00462dc9(param_1 + 0x18);
  FUN_00462dc9(param_1 + 0x4c);
  FUN_00462dc9(param_1 + 0x80);
  BVar1 = IsWindow(*(HWND *)(param_1 + 8));
  if (BVar1 != 0) {
    LockWindowUpdate((HWND)0x0);
  }
  FUN_00463111(param_1 + 0xb4);
  FUN_00463111(param_1 + 0xe0);
  return;
}

