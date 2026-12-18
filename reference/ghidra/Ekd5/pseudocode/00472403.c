/* Ghidra pseudocode, not original source. Address: 00472403 */

void __cdecl FUN_00472403(HDC param_1,undefined4 *param_2,int *param_3,int param_4,uint param_5)

{
  HICON hIcon;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  FUN_0040b7eb(param_2,&local_14,&local_18);
  local_10 = ((param_3[3] + param_3[1]) - local_18) / 2;
  local_8 = *param_3 + 1 + ((param_3[3] - param_3[1]) - local_18) / 2;
  local_c = ((param_3[2] - ((param_3[3] - param_3[1]) - local_18) / 2) - local_14) + -1;
  if (param_4 == 0) {
    hIcon = (HICON)FUN_0040b80c(param_2);
    DrawStateA(param_1,(HBRUSH)0x0,(DRAWSTATEPROC)0x0,(LPARAM)hIcon,0,local_8,local_10,local_14,
               local_14,0x23);
    if ((param_5 & 2) != 0) {
      DrawStateA(param_1,(HBRUSH)0x0,(DRAWSTATEPROC)0x0,(LPARAM)hIcon,0,local_c,local_10,local_18,
                 local_18,0x23);
    }
    DestroyIcon(hIcon);
  }
  else {
    FUN_0040b75f(param_2,param_1,local_8,local_10);
    if ((param_5 & 2) != 0) {
      FUN_0040b75f(param_2,param_1,local_c,local_10);
    }
  }
  return;
}

