/* Ghidra pseudocode, not original source. Address: 0046823a */

void __fastcall FUN_0046823a(int param_1)

{
  HWND hWnd;
  HWND local_c;
  HWND local_8;
  
  FUN_004623a6(*(HWND *)(param_1 + 0x50),*(HWND *)(param_1 + 0x54));
  hWnd = GetDlgItem(*(HWND *)(param_1 + 0x50),0x405);
  FUN_0046280a((void *)(param_1 + 0xe8c),hWnd);
  local_c = GetDlgItem(*(HWND *)(param_1 + 0x50),0x5b1);
  local_8 = GetDlgItem(*(HWND *)(param_1 + 0x50),0x3eb);
  FUN_00472281(hWnd,0x486ca0,(int)&local_c);
  SendMessageA(hWnd,0x130c,0,0);
  return;
}

