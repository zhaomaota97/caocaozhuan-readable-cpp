/* Ghidra pseudocode, not original source. Address: 10001160 */


undefined4 CDAudioStop(void)

{
  HWND hWnd;
  
                    /* 0x1160  19  CDAudioStop */
  hWnd = FUN_10001080();
  if (hWnd != (HWND)0x0) {
    PostMessageA(hWnd,0x1980,0,0);
  }
  return 1;
}

