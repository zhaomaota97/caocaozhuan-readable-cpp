/* Ghidra pseudocode, not original source. Address: 00479b59 */

undefined4 FUN_00479b59(void)

{
  BOOL BVar1;
  
  DAT_004b7504 = 0;
  BVar1 = IsWindow(DAT_004b7508);
  if ((BVar1 == 0) &&
     (DAT_004b7508 = CreateDialogParamA(DAT_004b6a60,(LPCSTR)0xa6,DAT_004b6a68,FUN_00479164,0),
     DAT_004b7508 == (HWND)0x0)) {
    return 0;
  }
  ShowWindow(DAT_004b7508,0);
  return 1;
}

