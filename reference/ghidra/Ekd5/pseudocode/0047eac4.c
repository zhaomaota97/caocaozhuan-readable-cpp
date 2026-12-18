/* Ghidra pseudocode, not original source. Address: 0047eac4 */

void FUN_0047eac4(void)

{
  BOOL BVar1;
  tagMSG local_20;
  
  BVar1 = PeekMessageA(&local_20,(HWND)0x0,0,0,1);
  if (BVar1 != 0) {
    TranslateMessage(&local_20);
    DispatchMessageA(&local_20);
  }
  return;
}

