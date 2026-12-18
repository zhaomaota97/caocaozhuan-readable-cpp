/* Ghidra pseudocode, not original source. Address: 00470431 */

int * __thiscall FUN_00470431(void *this,int *param_1)

{
  BOOL BVar1;
  tagRECT local_1c;
  int local_c;
  int local_8;
  
  local_c = 0;
  local_8 = 0;
  BVar1 = IsWindow(*(HWND *)((int)this + 4));
  if (BVar1 != 0) {
    GetWindowRect(*(HWND *)((int)this + 4),&local_1c);
    local_c = local_1c.right - local_1c.left;
    local_8 = local_1c.bottom - local_1c.top;
  }
  *param_1 = local_c;
  param_1[1] = local_8;
  return param_1;
}

