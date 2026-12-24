/* Ghidra pseudocode, not original source. Address: 10001140 */


undefined4 CDAudioResume(void)

{
  HWND hWnd;
  
                    /* 0x1140  18  CDAudioResume */
  hWnd = FUN_10001080();
  if (hWnd != (HWND)0x0) {
    PostMessageA(hWnd,0x1983,0,0);
  }
  return 1;
}

