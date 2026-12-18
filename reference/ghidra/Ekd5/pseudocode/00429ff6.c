/* Ghidra pseudocode, not original source. Address: 00429ff6 */

void FUN_00429ff6(void)

{
  HCURSOR pHVar1;
  
  pHVar1 = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f02);
  pHVar1 = SetCursor(pHVar1);
  DAT_00498070 = 0;
  DAT_0049cee4 = 0xffff;
  DAT_0049cee0 = 0xff;
  FUN_004297ca();
  FUN_00427b5c();
  FUN_00428857();
  FUN_004297a8();
  FUN_0042a054();
  SetCursor(pHVar1);
  return;
}

