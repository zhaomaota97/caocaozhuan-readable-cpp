/* Ghidra pseudocode, not original source. Address: 00462dc9 */

void __fastcall FUN_00462dc9(int param_1)

{
  BOOL BVar1;
  
  *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + -1;
  if ((*(int *)(param_1 + 0x14) == 0) && (BVar1 = IsWindow(*(HWND *)(param_1 + 8)), BVar1 != 0)) {
    FUN_00462cf4(param_1);
    return;
  }
  if (*(int *)(param_1 + 0x14) < 0) {
    *(undefined4 *)(param_1 + 0x14) = 0;
  }
  return;
}

