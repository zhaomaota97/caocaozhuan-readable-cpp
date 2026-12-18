/* Ghidra pseudocode, not original source. Address: 00467f2e */

void __fastcall FUN_00467f2e(int *param_1)

{
  int iVar1;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_10;
  uint local_c;
  int local_8;
  
  if ((char)param_1[5] == '\0') {
    local_2c = 0;
    local_28 = 0xc;
    local_24 = 3;
    local_20 = 5;
    local_1c = 1;
    local_18 = 2;
    local_14 = 10;
    local_10 = 7;
    FUN_00463cfb(param_1,7,(int)&local_2c);
    FUN_004676ef(param_1);
  }
  else {
    SendMessageA((HWND)param_1[4],0x1009,0,0);
  }
  FUN_004668e1(param_1,param_1 + 0x14,0xff,(void *)0x0,1);
  FUN_00464d2b(param_1,0,0);
  local_8 = 0;
  local_c = local_c & 0xffffff00;
  while ((local_c & 0xff) < 3) {
    iVar1 = FUN_00466d5d(param_1,(int)(param_1 + (local_8 + 200) * 3 + 0x14),(char)local_c,
                         (void *)0x0);
    local_8 = local_8 + iVar1;
    local_c = CONCAT31(local_c._1_3_,(char)local_c + '\x01');
  }
  FUN_004640cd(param_1);
  return;
}

