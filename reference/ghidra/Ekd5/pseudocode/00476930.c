/* Ghidra pseudocode, not original source. Address: 00476930 */

void __cdecl FUN_00476930(HWND param_1,uint param_2,uint param_3,int param_4)

{
  HWND hWnd;
  
  hWnd = GetDlgItem(param_1,param_2 & 0xffff);
  SendMessageA(hWnd,0x401,0,param_4 << 0x10);
  SendMessageA(hWnd,0x402,param_3 & 0xffff,0);
  return;
}

