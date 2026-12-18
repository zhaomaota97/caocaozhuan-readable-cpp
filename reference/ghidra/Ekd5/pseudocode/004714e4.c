/* Ghidra pseudocode, not original source. Address: 004714e4 */

void __cdecl
FUN_004714e4(HDC param_1,HWND param_2,UINT param_3,DWORD param_4,LONG *param_5,
            LPDRAWTEXTPARAMS param_6,int param_7)

{
  int iVar1;
  BOOL BVar2;
  CHAR local_114 [256];
  tagRECT local_14;
  
  if (param_5 == (LONG *)0x0) {
    GetClientRect(param_2,&local_14);
  }
  else {
    local_14.left = *param_5;
    local_14.top = param_5[1];
    local_14.right = param_5[2];
    local_14.bottom = param_5[3];
  }
  iVar1 = GetWindowTextA(param_2,local_114,0x100);
  BVar2 = IsWindowEnabled(param_2);
  if (BVar2 == 0) {
    param_4 = GetSysColor(0x10);
    param_7 = 1;
  }
  FUN_00471411(param_1,local_114,iVar1,param_3,param_4,&local_14,param_6,param_7);
  return;
}

