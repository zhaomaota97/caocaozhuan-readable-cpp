/* Ghidra pseudocode, not original source. Address: 0047ee63 */

HDC __cdecl FUN_0047ee63(int param_1,int param_2,int param_3)

{
  int iVar1;
  HDC hdc;
  HGDIOBJ h;
  HGDIOBJ pvVar2;
  BITMAPINFO local_430 [24];
  void *local_8;
  
  iVar1 = FUN_0047f36e((undefined4 *)local_430);
  if (iVar1 == 0) {
    return (HDC)0x0;
  }
  if (local_430[0].bmiHeader.biHeight < 0) {
    *(undefined4 *)(&DAT_004b8a48 + param_1 * 4) = 0xffffffff;
    *(int *)(&DAT_004ba570 + param_1 * 4) = param_2;
  }
  else {
    *(undefined4 *)(&DAT_004b8a48 + param_1 * 4) = 1;
    *(int *)(&DAT_004ba570 + param_1 * 4) = -param_2;
  }
  local_430[0].bmiHeader.biWidth = param_2;
  local_430[0].bmiHeader.biHeight = (param_3 + 0x10) * local_430[0].bmiHeader.biHeight;
  hdc = FUN_0047f33e();
  if (hdc != (HDC)0x0) {
    h = (HGDIOBJ)FUN_0047f3cc(hdc,local_430,&local_8);
    if (h == (HGDIOBJ)0x0) {
      DeleteDC(hdc);
      hdc = (HDC)0x0;
    }
    else {
      pvVar2 = SelectObject(hdc,h);
      *(HGDIOBJ *)(&DAT_004b78f8 + param_1 * 4) = pvVar2;
      (&DAT_004b7750)[param_1] = h;
    }
  }
  return hdc;
}

