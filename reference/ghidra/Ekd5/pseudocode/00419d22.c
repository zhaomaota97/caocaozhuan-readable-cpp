/* Ghidra pseudocode, not original source. Address: 00419d22 */

void __thiscall FUN_00419d22(void *this,int param_1)

{
  HWND pHVar1;
  uint local_8;
  
  FUN_0041a0c0(this);
  *(undefined4 *)((int)this + 0x14) = 1;
  *(undefined4 *)((int)this + 0x18) = 1;
  *(undefined4 *)((int)this + 0x1c) = 1;
  if (*(int *)this == 0) {
    pHVar1 = CreateDialogParamA(DAT_004b6a60,(LPCSTR)0x129,DAT_004b6a68,FUN_004195af,0);
    *(HWND *)this = pHVar1;
  }
  if (*(int *)((int)this + 4) == 0) {
    pHVar1 = CreateDialogParamA(DAT_004b6a60,(LPCSTR)0x129,DAT_004b6a68,FUN_004199cb,0);
    *(HWND *)((int)this + 4) = pHVar1;
  }
  if (*(int *)((int)this + 8) == 0) {
    pHVar1 = CreateDialogParamA(DAT_004b6a60,(LPCSTR)0x129,DAT_004b6a68,FUN_00419ae8,0);
    *(HWND *)((int)this + 8) = pHVar1;
  }
  if (*(int *)((int)this + 0xc) == 0) {
    pHVar1 = CreateDialogParamA(DAT_004b6a60,(LPCSTR)0x129,DAT_004b6a68,FUN_00419c05,0);
    *(HWND *)((int)this + 0xc) = pHVar1;
  }
  FUN_00419ec4();
  for (local_8 = 0; local_8 < 4; local_8 = local_8 + 1) {
    FUN_00419f22(this,0,0,0x280,0x1b8,local_8);
    ShowWindow(*(HWND *)((int)this + local_8 * 4),5);
    RedrawWindow(*(HWND *)((int)this + local_8 * 4),(RECT *)0x0,(HRGN)0x0,0x101);
    if (param_1 == 0) {
      FUN_00403340(&DAT_004b1b18,4);
      FUN_0042c4e0();
    }
  }
  FUN_004768c0();
  *(undefined1 *)((int)this + 0x10) = 0;
  return;
}

