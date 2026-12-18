/* Ghidra pseudocode, not original source. Address: 00462d7c */

void __fastcall FUN_00462d7c(int param_1)

{
  BOOL BVar1;
  
  BVar1 = IsWindow(*(HWND *)(param_1 + 8));
  if (BVar1 != 0) {
    BVar1 = IsWindowVisible(*(HWND *)(param_1 + 0xc));
    if ((BVar1 != 0) && (*(int *)(param_1 + 0x14) == 0)) {
      FUN_00462bde(param_1);
    }
  }
  *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
  return;
}

