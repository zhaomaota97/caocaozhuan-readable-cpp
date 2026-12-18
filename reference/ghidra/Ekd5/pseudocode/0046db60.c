/* Ghidra pseudocode, not original source. Address: 0046db60 */

void __fastcall FUN_0046db60(int param_1)

{
  HWND hWnd;
  tagRECT *lpRect;
  tagRECT local_2c;
  int local_1c;
  int local_18;
  tagRECT local_14;
  
  GetWindowRect(DAT_004b6a68,&local_14);
  GetWindowRect(*(HWND *)(param_1 + 4),&local_2c);
  local_18 = ((local_14.right + local_14.left) - (local_2c.right - local_2c.left)) / 2;
  local_1c = ((local_14.bottom + local_14.top) - (local_2c.bottom - local_2c.top)) / 2;
  lpRect = &local_2c;
  hWnd = (HWND)FUN_0041a170(param_1 + 0xc);
  GetWindowRect(hWnd,lpRect);
  if (local_1c < local_2c.bottom) {
    local_1c = local_2c.bottom;
  }
  SetWindowPos(*(HWND *)(param_1 + 4),(HWND)0x0,local_18,local_1c,0,0,5);
  return;
}

