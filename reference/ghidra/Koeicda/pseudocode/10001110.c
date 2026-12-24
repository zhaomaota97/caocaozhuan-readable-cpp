/* Ghidra pseudocode, not original source. Address: 10001110 */


undefined4 __cdecl CDAudioPlayTrack(undefined4 param_1,WPARAM param_2)

{
  HWND hWnd;
  
                    /* 0x1110  17  CDAudioPlayTrack */
  hWnd = FUN_10001080();
  if (hWnd != (HWND)0x0) {
    PostMessageA(hWnd,0x1979,param_2,0);
  }
  return 1;
}

