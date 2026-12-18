/* Ghidra pseudocode, not original source. Address: 0047f36e */

void FUN_0047f36e(undefined4 *param_1)

{
  HDC hdc;
  
  hdc = GetDC((HWND)0x0);
  GetDeviceCaps(hdc,0xc);
  ReleaseDC((HWND)0x0,hdc);
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  *(undefined1 *)(param_1 + 10) = 0;
  *(undefined1 *)((int)param_1 + 0x2a) = 0;
  *(undefined1 *)((int)param_1 + 0x29) = 0;
  *(undefined1 *)((int)param_1 + 0x2b) = 0;
  *param_1 = 0x28;
  param_1[1] = 1;
  param_1[2] = 1;
  *(undefined2 *)(param_1 + 3) = 1;
  *(undefined2 *)((int)param_1 + 0xe) = 8;
  return;
}

