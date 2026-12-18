/* Ghidra pseudocode, not original source. Address: 0045e87d */

undefined4 FUN_0045e87d(HWND param_1,uint param_2,HDC param_3,HWND param_4)

{
  if (param_2 < 0x111) {
    if (param_2 == 0x110) {
      FUN_0045ea9f(param_1);
      FUN_0045c528(DAT_004b5e84,(int)param_1);
      FUN_0045daf5(DAT_004b5e84);
      FUN_0045d217(DAT_004b5e84);
      FUN_0045ce20(DAT_004b5e84);
      FUN_0045e3f9((int)DAT_004b5e84);
      FUN_0045c697(DAT_004b5e84);
      FUN_004623a6(param_1,DAT_004b6a68);
    }
    else if (param_2 == 0x2b) {
      FUN_00471fde(&param_4->unused,1,(LONG *)0x0);
    }
  }
  else if (param_2 < 0x136) {
    if (param_2 == 0x135) {
      FUN_00471981(param_3,param_4,1,(undefined4 *)0x0,(LONG *)0x0);
    }
    else if (param_2 == 0x111) {
      if (((uint)param_3 & 0xffff) == 1) {
        FUN_00403340(&DAT_004b1b18,2);
        FUN_0042c4e0();
        FUN_0047467a(&DAT_004b69b0,5,1);
        FUN_0045f0e0();
        EndDialog(param_1,0);
      }
      if (((uint)param_3 & 0xffff) == 2) {
        FUN_0045c085(DAT_004b5e84,0xff);
        FUN_0045d7f4((int)DAT_004b5e84);
        FUN_0045f0e0();
        FUN_004768c0();
        EndDialog(param_1,0);
      }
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
      FUN_0045d42e(DAT_004b5e84,param_3,param_4);
    }
  }
  else if (param_2 == 0x311) {
    FUN_0047257e(param_1);
  }
  return 0;
}

