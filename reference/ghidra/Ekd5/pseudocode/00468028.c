/* Ghidra pseudocode, not original source. Address: 00468028 */

void __fastcall FUN_00468028(int *param_1)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  
  if ((char)param_1[5] == '\0') {
    local_18 = 0;
    local_14 = 0xb;
    local_10 = 4;
    local_c = 5;
    local_8 = 4;
    FUN_00463cfb(param_1,4,(int)&local_18);
    FUN_004676ef(param_1);
  }
  else {
    SendMessageA((HWND)param_1[4],0x1009,0,0);
  }
  FUN_00466a73(param_1,(int)(param_1 + 0x14));
  param_1[7] = 0;
  FUN_004640cd(param_1);
  return;
}

