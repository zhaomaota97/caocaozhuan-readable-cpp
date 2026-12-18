/* Ghidra pseudocode, not original source. Address: 00467e57 */

void __fastcall FUN_00467e57(int *param_1)

{
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  
  if ((char)param_1[5] == '\0') {
    local_14 = 0;
    local_10 = 4;
    local_c = 0xb;
    local_8 = 3;
    FUN_00463cfb(param_1,3,(int)&local_14);
    FUN_004676ef(param_1);
  }
  else {
    SendMessageA((HWND)param_1[4],0x1009,0,0);
  }
  FUN_00466a73(param_1,(int)(param_1 + 0x15));
  param_1[7] = 0;
  FUN_00465ff9(param_1[0x14],(HWND)param_1[3],(HWND)param_1[4]);
  return;
}

