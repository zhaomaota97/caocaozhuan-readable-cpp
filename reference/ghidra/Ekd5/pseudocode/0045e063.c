/* Ghidra pseudocode, not original source. Address: 0045e063 */

byte __thiscall FUN_0045e063(void *this,POINT *param_1)

{
  byte bVar1;
  HWND pHVar2;
  
  pHVar2 = GetCapture();
  if (DAT_004b5fe8 == pHVar2) {
    bVar1 = FUN_0045df3c(param_1);
    ReleaseCapture();
  }
  else {
    bVar1 = 0xff;
  }
  if (bVar1 < 2) {
    *(undefined1 *)((int)this + 0x104) = 0xff;
    if (((bVar1 == 1) && (1 < DAT_0048e3a8)) && (DAT_0048e3a8 < 6)) {
      DAT_0048e3a8 = DAT_0048e3a8 + 1;
      if (5 < DAT_0048e3a8) {
        DAT_0048e3a8 = 2;
      }
      DAT_0048e3b4 = DAT_0048e3a8;
    }
    DAT_0048e3a8 = *(int *)(&DAT_0048e3b0 + (uint)bVar1 * 4);
    FUN_0045f7d0(this);
    FUN_0045d217(this);
    FUN_0045e3f9((int)this);
  }
  else if (*(byte *)((int)this + 0x104) < 2) {
    *(undefined1 *)((int)this + 0x104) = 0xff;
    FUN_0045e3f9((int)this);
  }
  return bVar1;
}

