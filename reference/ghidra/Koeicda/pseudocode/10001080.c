/* Ghidra pseudocode, not original source. Address: 10001080 */


HWND FUN_10001080(void)

{
  HWND pHVar1;
  undefined4 uVar2;
  
  pHVar1 = DAT_10008904;
  if ((DAT_10008904 == (HWND)0x0) &&
     (pHVar1 = FindWindowA("TTWinampPlayerForm","MP3Serv"), DAT_10008904 = pHVar1,
     pHVar1 == (HWND)0x0)) {
    if ((DAT_10008030 != 0) && (uVar2 = FUN_10001010("Mp3SERV.DAT",(LPSTR)0x0), (char)uVar2 != '\0')
       ) {
      DAT_10008030 = 0;
      DAT_10008904 = FindWindowA("TTWinAmpPlayerForm","MP3Serv");
      return DAT_10008904;
    }
    DAT_10008030 = 0;
    pHVar1 = (HWND)0x0;
  }
  return pHVar1;
}

