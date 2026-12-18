/* Ghidra pseudocode, not original source. Address: 0047f33e */

HDC FUN_0047f33e(void)

{
  HDC hdc;
  HDC hdc_00;
  
  hdc = GetDC((HWND)0x0);
  hdc_00 = CreateCompatibleDC(hdc);
  if (hdc_00 != (HDC)0x0) {
    SetStretchBltMode(hdc_00,3);
  }
  ReleaseDC((HWND)0x0,hdc);
  return hdc_00;
}

