/* Ghidra pseudocode, not original source. Address: 004623a6 */

void __cdecl FUN_004623a6(HWND param_1,HWND param_2)

{
  BOOL BVar1;
  tagRECT local_2c;
  int local_1c;
  int local_18;
  tagRECT local_14;
  
  GetWindowRect(param_1,&local_2c);
  BVar1 = IsWindowVisible(param_2);
  if (BVar1 != 0) {
    BVar1 = IsIconic(param_2);
    if (BVar1 == 0) {
      GetWindowRect(param_2,&local_14);
      goto LAB_004623f6;
    }
  }
  SystemParametersInfoA(0x30,0,&local_14,0);
LAB_004623f6:
  local_18 = ((local_14.right + local_14.left) - (local_2c.right - local_2c.left)) / 2;
  local_1c = ((local_14.bottom + local_14.top) - (local_2c.bottom - local_2c.top)) / 2;
  SystemParametersInfoA(0x30,0,&local_14,0);
  if (local_18 < local_14.left) {
    local_18 = local_14.left;
  }
  if (local_1c < local_14.top) {
    local_1c = local_14.top;
  }
  if (local_14.right < (local_18 + local_2c.right) - local_2c.left) {
    local_18 = local_14.right - (local_2c.right - local_2c.left);
  }
  if (local_14.bottom < (local_1c + local_2c.bottom) - local_2c.top) {
    local_1c = local_14.bottom - (local_2c.bottom - local_2c.top);
  }
  SetWindowPos(param_1,(HWND)0x0,local_18,local_1c,0,0,5);
  return;
}

