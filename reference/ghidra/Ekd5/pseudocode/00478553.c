/* Ghidra pseudocode, not original source. Address: 00478553 */

undefined4 FUN_00478553(HWND param_1,int param_2,HDC param_3,HWND param_4)

{
  if (param_2 == 0x110) {
    FUN_004783c1(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48,param_1);
  }
  else if (param_2 == 0x136) {
    FUN_0047128b(param_3,param_4,1,(LONG *)0x0);
  }
  else {
    if (param_2 != 0x138) {
      return 0;
    }
    FUN_0047158b(param_3,param_4,1,(LONG *)0x0);
  }
  return 1;
}

