/* Ghidra pseudocode, not original source. Address: 004639d7 */

void __fastcall FUN_004639d7(int param_1)

{
  undefined4 local_30 [5];
  uint local_1c;
  WPARAM local_c;
  int local_8;
  
  local_8 = SendMessageA(*(HWND *)(param_1 + 8),0x1200,0,0);
  local_30[0] = 4;
  for (local_c = 0; (int)local_c < local_8; local_c = local_c + 1) {
    SendMessageA(*(HWND *)(param_1 + 8),0x1203,local_c,(LPARAM)local_30);
    local_1c = local_1c & 0xffffbfff | 0x8000;
    SendMessageA(*(HWND *)(param_1 + 8),0x1204,local_c,(LPARAM)local_30);
  }
  return;
}

