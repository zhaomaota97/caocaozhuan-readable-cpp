/* Ghidra pseudocode, not original source. Address: 004603c1 */

UINT FUN_004603c1(HWND param_1,uint param_2,HWND param_3,uint param_4)

{
  int iVar1;
  UINT UVar2;
  
  if (param_2 < 0x11) {
    if ((param_2 == 0x10) || (param_2 == 2)) {
      ShowWindow(param_1,0);
      return 0;
    }
  }
  else if (param_2 < 0x201) {
    if (param_2 == 0x200) {
      if ((((uint)param_3 & 1) != 0) && (iVar1 = FUN_0041a170(0x4b5f80), iVar1 != 0)) {
        FUN_00460ec2(&DAT_004b5f80,param_1,param_4);
      }
    }
    else if (param_2 == 0x111) {
      if (param_3 == (HWND)0x9cbd) {
        ShowWindow(param_1,0);
      }
      UVar2 = DefWindowProcA(param_1,0x111,(WPARAM)param_3,param_4);
      return UVar2;
    }
  }
  else if (param_2 == 0x201) {
    iVar1 = FUN_0044f920(0x4b3d08);
    if ((iVar1 != 0) && (iVar1 = FUN_0041a170(0x4b5f80), iVar1 != 0)) {
      FUN_00460cb1(&DAT_004b5f80,param_1,param_4);
    }
  }
  else if (param_2 == 0x202) {
    FUN_00461157((int *)&DAT_004b5f80);
  }
  else if (param_2 == 0x311) {
    FUN_0047257e(param_1);
  }
  UVar2 = FUN_0047ef5f(param_1,param_2,param_3,param_4);
  return UVar2;
}

