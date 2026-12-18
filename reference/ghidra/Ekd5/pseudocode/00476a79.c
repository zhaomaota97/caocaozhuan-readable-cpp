/* Ghidra pseudocode, not original source. Address: 00476a79 */

void __cdecl FUN_00476a79(HWND param_1)

{
  HWND hWnd;
  RECT *lprcUpdate;
  HRGN hrgnUpdate;
  UINT flags;
  int local_1c [6];
  
  local_1c[0] = 0x566;
  local_1c[1] = 0x567;
  local_1c[2] = 0x568;
  local_1c[3] = 0x569;
  local_1c[4] = 0x56a;
  for (local_1c[5] = 0; local_1c[5] < 5; local_1c[5] = local_1c[5] + 1) {
    flags = 1;
    hrgnUpdate = (HRGN)0x0;
    lprcUpdate = (RECT *)0x0;
    hWnd = GetDlgItem(param_1,local_1c[local_1c[5]]);
    RedrawWindow(hWnd,lprcUpdate,hrgnUpdate,flags);
  }
  return;
}

