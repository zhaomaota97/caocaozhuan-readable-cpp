/* Ghidra pseudocode, not original source. Address: 100013d0 */


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 FUN_100013d0(HWND param_1,DWORD *param_2)

{
  BOOL BVar1;
  HMENU pHVar2;
  DWORD DVar3;
  DWORD local_1c;
  tagRECT local_18;
  uint local_8;
  
  local_8 = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  local_1c = 0;
  GetWindowThreadProcessId(param_1,&local_1c);
  if (local_1c == *param_2) {
    BVar1 = IsWindowVisible(param_1);
    if (BVar1 != 0) {
      pHVar2 = GetMenu(param_1);
      if (pHVar2 != (HMENU)0x0) {
        local_18.left = 0;
        local_18.top = 0;
        local_18.right = 0;
        local_18.bottom = 0;
        GetWindowRect(param_1,&local_18);
        if ((local_18.right - local_18.left < 1) || (local_18.bottom - local_18.top < 1)) {
          DVar3 = 0;
        }
        else {
          DVar3 = (local_18.bottom - local_18.top) * (local_18.right - local_18.left);
        }
        if ((param_2[1] == 0) || ((int)param_2[2] < (int)DVar3)) {
          param_2[1] = (DWORD)param_1;
          param_2[2] = DVar3;
        }
      }
    }
  }
  return 1;
}

