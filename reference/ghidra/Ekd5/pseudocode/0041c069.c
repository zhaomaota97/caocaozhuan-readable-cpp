/* Ghidra pseudocode, not original source. Address: 0041c069 */

undefined4 FUN_0041c069(HWND param_1,uint param_2,HDC param_3,HWND param_4)

{
  if (param_2 < 0x111) {
    if (param_2 != 0x110) {
      if (param_2 != 0x2b) {
        return 0;
      }
      FUN_00471fde(&param_4->unused,1,(LONG *)0x0);
    }
  }
  else if (param_2 < 0x136) {
    if (param_2 != 0x135) {
      if (param_2 == 0x111) {
        switch((uint)param_3 & 0xffff) {
        case 0x403:
          EndDialog(param_1,1);
          DAT_0049773c = 0;
          return 0;
        case 0x404:
          EndDialog(param_1,1);
          DAT_0049773c = 1;
          return 0;
        case 0x422:
          EndDialog(param_1,1);
          DAT_0049773c = 2;
          return 0;
        case 0x423:
          EndDialog(param_1,1);
          DAT_0049773c = 3;
          return 1;
        }
      }
      return 0;
    }
    FUN_00471981(param_3,param_4,1,(undefined4 *)0x0,(LONG *)0x0);
  }
  else if (param_2 < 0x310) {
    if (param_2 == 0x30f) {
      FUN_0047252b(param_1);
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
  }
  else {
    if (param_2 != 0x311) {
      return 0;
    }
    FUN_0047257e(param_1);
  }
  return 1;
}

