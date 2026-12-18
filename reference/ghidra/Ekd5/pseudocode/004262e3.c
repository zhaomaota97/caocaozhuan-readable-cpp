/* Ghidra pseudocode, not original source. Address: 004262e3 */

void __fastcall FUN_004262e3(int *param_1)

{
  HWND pHVar1;
  
  pHVar1 = GetActiveWindow();
  if (pHVar1 == (HWND)*param_1) {
    SetCursor((HCURSOR)(&DAT_00497ff0)[param_1[3]]);
  }
  return;
}

