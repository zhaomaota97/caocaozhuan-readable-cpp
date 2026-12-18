/* Ghidra pseudocode, not original source. Address: 0047963c */

void __cdecl FUN_0047963c(HWND param_1)

{
  HWND hWnd;
  RECT *lprcUpdate;
  HRGN hrgnUpdate;
  UINT flags;
  int local_14 [4];
  
  local_14[0] = 0x560;
  local_14[1] = 0x564;
  local_14[2] = 0x565;
  for (local_14[3] = 0; local_14[3] < 3; local_14[3] = local_14[3] + 1) {
    flags = 1;
    hrgnUpdate = (HRGN)0x0;
    lprcUpdate = (RECT *)0x0;
    hWnd = GetDlgItem(param_1,local_14[local_14[3]]);
    RedrawWindow(hWnd,lprcUpdate,hrgnUpdate,flags);
  }
  return;
}

