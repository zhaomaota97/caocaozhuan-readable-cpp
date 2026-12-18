/* Ghidra pseudocode, not original source. Address: 00476adf */

undefined4 FUN_00476adf(HWND param_1,int param_2,HDC param_3,HWND param_4)

{
  if (param_2 == 0x110) {
    FUN_00476987(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48,param_1);
  }
  else if (param_2 == 0x136) {
    FUN_0047128b(param_3,param_4,1,(LONG *)0x0);
  }
  else if (param_2 == 0x138) {
    FUN_0047158b(param_3,param_4,1,(LONG *)0x0);
    FUN_00476b85(param_3,param_4,
                 (ushort *)(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48));
  }
  return 0;
}

