/* Ghidra pseudocode, not original source. Address: 0045e002 */

byte __thiscall FUN_0045e002(void *this,POINT *param_1)

{
  byte bVar1;
  HWND pHVar2;
  
  pHVar2 = GetCapture();
  if (DAT_004b5fe8 == pHVar2) {
    bVar1 = FUN_0045df3c(param_1);
  }
  else {
    bVar1 = 0xff;
  }
  if (bVar1 != *(byte *)((int)this + 0x104)) {
    *(byte *)((int)this + 0x104) = bVar1;
    FUN_0045e3f9((int)this);
  }
  return bVar1;
}

