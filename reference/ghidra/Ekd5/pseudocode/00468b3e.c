/* Ghidra pseudocode, not original source. Address: 00468b3e */

void __fastcall FUN_00468b3e(int *param_1)

{
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  
  if ((char)param_1[5] == '\0') {
    local_1c = 0;
    local_18 = 4;
    local_14 = 5;
    local_10 = 0xb;
    local_c = 6;
    local_8 = 5;
    FUN_00463cfb(param_1,5,(int)&local_1c);
    FUN_004676ef(param_1);
  }
  else {
    SendMessageA((HWND)param_1[4],0x1009,0,0);
  }
  FUN_00466c87(param_1,(int)(param_1 + 0x14));
  FUN_00464d2b(param_1,0,0);
  FUN_004640cd(param_1);
  return;
}

