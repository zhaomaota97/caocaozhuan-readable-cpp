/* Ghidra pseudocode, not original source. Address: 0046b32a */

void __fastcall FUN_0046b32a(int *param_1)

{
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined1 local_8;
  
  if ((char)param_1[5] == '\0') {
    local_20 = 0;
    local_1c = 3;
    local_18 = 1;
    local_14 = 2;
    local_10 = 5;
    local_c = 9;
    local_8 = 6;
    FUN_00463cfb(param_1,6,(int)&local_20);
    FUN_004676ef(param_1);
  }
  else {
    SendMessageA((HWND)param_1[4],0x1009,0,0);
  }
  FUN_0046677d(param_1,param_1 + 0x15,0xff,(void *)0x0,1);
  FUN_00464d2b(param_1,0,0);
  FUN_004640cd(param_1);
  SetFocus((HWND)param_1[4]);
  return;
}

