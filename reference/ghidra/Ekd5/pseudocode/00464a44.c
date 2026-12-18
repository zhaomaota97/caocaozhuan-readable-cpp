/* Ghidra pseudocode, not original source. Address: 00464a44 */

void __fastcall FUN_00464a44(int param_1)

{
  HWND pHVar1;
  
  pHVar1 = ChildWindowFromPoint(*(HWND *)(param_1 + 0x10),(POINT)0x0);
  if ((pHVar1 != (HWND)0x0) && (pHVar1 != *(HWND *)(param_1 + 0x10))) {
    FUN_0046280a((void *)(param_1 + 0x40),pHVar1);
  }
  return;
}

