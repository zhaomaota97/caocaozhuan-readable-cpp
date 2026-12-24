/* Ghidra pseudocode, not original source. Address: 100010f0 */


undefined4 CDAudioPause(void)

{
  HWND hWnd;
  
                    /* 0x10f0  15  CDAudioPause */
  hWnd = FUN_10001080();
  if (hWnd != (HWND)0x0) {
    PostMessageA(hWnd,0x1982,0,0);
  }
  return 1;
}

