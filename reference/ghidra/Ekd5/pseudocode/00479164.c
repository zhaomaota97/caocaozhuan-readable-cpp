/* Ghidra pseudocode, not original source. Address: 00479164 */

undefined4 FUN_00479164(HWND param_1,uint param_2,HDC param_3,HWND param_4)

{
  LRESULT LVar1;
  uint uVar2;
  
  if (param_2 < 0x2c) {
    if (param_2 == 0x2b) {
      FUN_00471fde(&param_4->unused,1,(LONG *)0x0);
    }
    else if (param_2 == 2) {
      ShowWindow(DAT_004b5fd0,0);
      SetParent(DAT_004b5fd0,(HWND)0x0);
    }
  }
  else if (param_2 < 0x111) {
    if (param_2 == 0x110) {
      FUN_00478f7b(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48,param_1);
    }
    else if ((param_2 == 0x4e) && (param_4[2].unused == -0x227)) {
      LVar1 = SendMessageA((HWND)param_4->unused,0x130b,0,0);
      FUN_004790da(LVar1);
    }
  }
  else if (param_2 < 0x136) {
    if (param_2 == 0x135) {
      FUN_00471981(param_3,param_4,1,(undefined4 *)0x0,(LONG *)0x0);
    }
    else if (param_2 == 0x111) {
      uVar2 = (uint)param_3 & 0xffff;
      if (uVar2 < 0x404) {
        if (uVar2 == 0x403) {
          DAT_004b7504 = FUN_0047fa9e(DAT_004b7504,1);
          FUN_00478688(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48,param_1);
          FUN_0047963c(param_1);
        }
        else if ((uVar2 != 0) && (uVar2 < 3)) {
          ShowWindow(param_1,0);
        }
      }
      else if ((uVar2 == 0x404) &&
              (uVar2 = FUN_0047fa89(DAT_004b7504,1,0x200),
              *(uint *)(&DAT_004b6cf0 + uVar2 * 4) < 0x200)) {
        DAT_004b7504 = uVar2;
        FUN_00478688(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + uVar2 * 4) * 0x48,DAT_004b7508);
        FUN_0047963c(param_1);
      }
    }
    else if (((param_2 == 0x112) && (param_3 != (HDC)0xf020)) && (param_3 == (HDC)0xf120)) {
      SendMessageA(DAT_004b5fd8,6,1,0);
      SendMessageA(DAT_004b6a68,6,1,0);
    }
  }
  else if (param_2 < 0x310) {
    if (param_2 == 0x30f) {
      FUN_0047252b(param_1);
    }
    else if (param_2 == 0x136) {
      FUN_0047128b(param_3,param_4,1,(LONG *)0x0);
    }
    else if (param_2 == 0x138) {
      FUN_0047158b(param_3,param_4,1,(LONG *)0x0);
      FUN_004794a2(param_3,param_4,
                   (ushort *)(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48));
    }
  }
  else if (param_2 == 0x311) {
    FUN_0047257e(param_1);
  }
  return 0;
}

