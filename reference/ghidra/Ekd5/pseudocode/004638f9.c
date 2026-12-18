/* Ghidra pseudocode, not original source. Address: 004638f9 */

WPARAM __thiscall FUN_004638f9(void *this,int *param_1)

{
  undefined4 local_44;
  int local_40;
  int local_20;
  WPARAM local_1c;
  int local_18;
  int local_14;
  int local_10;
  uint local_c;
  
  local_14 = *param_1;
  local_10 = param_1[1];
  SendMessageA(*(HWND *)((int)this + 8),0x1206,0,(LPARAM)&local_14);
  if ((local_c & 1) != 1) {
    local_18 = 0;
    local_44 = 1;
    local_20 = SendMessageA(*(HWND *)((int)this + 8),0x1200,0,0);
    for (local_1c = 0; (int)local_1c < local_20; local_1c = local_1c + 1) {
      SendMessageA(*(HWND *)((int)this + 8),0x1203,local_1c,(LPARAM)&local_44);
      if ((local_18 <= *param_1) && (*param_1 < local_18 + local_40)) {
        *param_1 = local_18 + local_40 / 2;
        return local_1c;
      }
      local_18 = local_18 + local_40;
    }
  }
  return 0xffffffff;
}

