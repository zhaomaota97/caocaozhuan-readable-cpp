/* Ghidra pseudocode, not original source. Address: 0046aeb8 */

void __fastcall FUN_0046aeb8(undefined4 *param_1)

{
  UINT uValue;
  HWND hWnd;
  BOOL bSigned;
  HWND local_c;
  HWND local_8;
  
  FUN_004623a6((HWND)*param_1,(HWND)param_1[1]);
  bSigned = 0;
  uValue = FUN_0040e1d0(0x4b0770);
  SetDlgItemInt((HWND)*param_1,0x475,uValue,bSigned);
  hWnd = GetDlgItem((HWND)*param_1,0x56d);
  FUN_0046280a(param_1 + 0x9f,hWnd);
  local_c = GetDlgItem((HWND)*param_1,0x5b1);
  local_8 = GetDlgItem((HWND)*param_1,0x3eb);
  FUN_00472281(hWnd,0x486c60,(int)&local_c);
  SendMessageA(hWnd,0x130c,0,0);
  return;
}

