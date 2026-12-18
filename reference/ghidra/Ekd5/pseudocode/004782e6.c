/* Ghidra pseudocode, not original source. Address: 004782e6 */

undefined4 FUN_004782e6(HWND param_1,uint param_2,HDC param_3,HWND param_4)

{
  if (param_2 < 0x111) {
    if (param_2 == 0x110) {
      FUN_00477b62(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48,param_1);
    }
    else if (param_2 == 2) {
      ShowWindow(DAT_004b5fd4,0);
      ShowWindow(DAT_004b6010,0);
      SetParent(DAT_004b5fd4,DAT_004b6a68);
      SetParent(DAT_004b6010,DAT_004b6a68);
    }
  }
  else if (param_2 == 0x136) {
    FUN_0047128b(param_3,param_4,1,(LONG *)0x0);
  }
  else if (param_2 == 0x138) {
    FUN_0047158b(param_3,param_4,1,(LONG *)0x0);
  }
  return 0;
}

