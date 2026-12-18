/* Ghidra pseudocode, not original source. Address: 004794a2 */

void __cdecl FUN_004794a2(HDC param_1,HWND param_2,ushort *param_3)

{
  byte bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined8 uVar2;
  tagRECT local_70;
  undefined1 local_60 [32];
  uint local_40 [3];
  uint local_34;
  int local_30 [5];
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  bVar1 = FUN_00477adc(param_3);
  local_34 = CONCAT31(local_34._1_3_,bVar1);
  local_30[0] = 0x560;
  local_30[1] = 0x564;
  local_30[2] = 0x565;
  local_14 = 1;
  local_10 = 3;
  local_c = 5;
  uVar2 = FUN_0040721b(param_3,extraout_EDX);
  local_40[0] = (uint)uVar2;
  local_40[1] = FUN_0040724a(param_3,(int)((ulonglong)uVar2 >> 0x20));
  bVar1 = FUN_00406650((int)param_3);
  local_40[2] = (uint)bVar1;
  uVar2 = FUN_0040721b(param_3,extraout_EDX_00);
  local_30[4] = (int)uVar2;
  local_1c = FUN_0040724a(param_3,(int)((ulonglong)uVar2 >> 0x20));
  local_18 = 100;
  if ((local_34 & 0xff) != 0xff) {
    bVar1 = FUN_004066e0(&DAT_004b2c50 + (local_34 & 0xff) * 0x24,0x10);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      local_14 = 2;
    }
    bVar1 = FUN_004066e0(&DAT_004b2c50 + (local_34 & 0xff) * 0x24,4);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      local_10 = 4;
    }
    local_40[0] = FUN_00472c90((int)(&DAT_004b2c50 + (local_34 & 0xff) * 0x24));
    local_40[1] = FUN_00472840((int)(&DAT_004b2c50 + (local_34 & 0xff) * 0x24));
  }
  local_8 = GetDlgCtrlID(param_2);
  local_30[3] = 0;
  while( true ) {
    if (2 < local_30[3]) {
      return;
    }
    if (local_30[local_30[3]] == local_8) break;
    local_30[3] = local_30[3] + 1;
  }
  FUN_004613f3(local_60,0,0,0,0x26);
  GetClientRect(param_2,&local_70);
  FUN_00461448(local_60,local_40[local_30[3]],local_30[local_30[3] + 4],local_30[local_30[3] + 4]);
  FUN_0046146f(local_60,param_1,&local_70,(char *)0x0,local_30[local_30[3] + 7]);
  return;
}

