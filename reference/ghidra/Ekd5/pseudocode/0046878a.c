/* Ghidra pseudocode, not original source. Address: 0046878a */

void __fastcall FUN_0046878a(int *param_1)

{
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  
  if ((char)param_1[5] == '\0') {
    local_24 = 0;
    local_20 = 3;
    local_1c = 8;
    local_18 = 5;
    local_14 = 0xb;
    local_10 = 7;
    local_c = 6;
    local_8 = 7;
    FUN_00463cfb(param_1,7,(int)&local_24);
    FUN_004676ef(param_1);
  }
  else {
    SendMessageA((HWND)param_1[4],0x1009,0,0);
  }
  FUN_00466b2d(param_1,(int)(param_1 + 0x15),0xff,(void *)0x0,1);
  FUN_00464d2b(param_1,0,0);
  FUN_004640cd(param_1);
  return;
}

