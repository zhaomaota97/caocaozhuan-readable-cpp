/* Ghidra pseudocode, not original source. Address: 00476b85 */

void __cdecl FUN_00476b85(HDC param_1,HWND param_2,ushort *param_3)

{
  int iVar1;
  byte bVar2;
  undefined4 extraout_EDX;
  undefined8 uVar3;
  tagRECT local_88;
  undefined1 local_78 [32];
  int local_58 [5];
  uint local_44;
  int local_40 [11];
  byte local_14 [8];
  undefined4 local_c;
  int local_8;
  
  bVar2 = FUN_00477adc(param_3);
  local_44 = CONCAT31(local_44._1_3_,bVar2);
  local_40[0] = 0x566;
  local_40[1] = 0x567;
  local_40[2] = 0x568;
  local_40[3] = 0x569;
  local_40[4] = 0x56a;
  local_14[0] = 3;
  local_14[1] = 3;
  local_14[2] = 3;
  local_14[3] = 3;
  local_14[4] = 3;
  local_40[5] = 0;
  local_40[6] = 0;
  local_40[7] = 0;
  local_40[8] = 0;
  local_40[9] = 0;
  uVar3 = FUN_00407126(param_3,extraout_EDX);
  local_58[0] = (int)uVar3;
  uVar3 = FUN_00407188(param_3,(int)((ulonglong)uVar3 >> 0x20));
  local_58[1] = (int)uVar3;
  uVar3 = FUN_00407157(param_3,(int)((ulonglong)uVar3 >> 0x20));
  local_58[2] = (int)uVar3;
  uVar3 = FUN_004071b9(param_3,(int)((ulonglong)uVar3 >> 0x20));
  local_58[3] = (int)uVar3;
  local_58[4] = FUN_004071ea(param_3,(int)((ulonglong)uVar3 >> 0x20));
  if ((local_44 & 0xff) != 0xff) {
    local_14[0] = FUN_0041df90((int)(&DAT_004b2c50 + (local_44 & 0xff) * 0x24));
    local_14[1] = FUN_0041dfd0((int)(&DAT_004b2c50 + (local_44 & 0xff) * 0x24));
    local_14[2] = FUN_0041dfb0((int)(&DAT_004b2c50 + (local_44 & 0xff) * 0x24));
    local_14[3] = FUN_0041dff0((int)(&DAT_004b2c50 + (local_44 & 0xff) * 0x24));
    local_14[4] = FUN_0041e010((int)(&DAT_004b2c50 + (local_44 & 0xff) * 0x24));
    local_40[5] = FUN_0043f4fe((int *)(&DAT_004b2c50 + (local_44 & 0xff) * 0x24));
    local_40[6] = FUN_0043f5e3((int *)(&DAT_004b2c50 + (local_44 & 0xff) * 0x24));
    local_40[7] = FUN_0043f595((int *)(&DAT_004b2c50 + (local_44 & 0xff) * 0x24));
    local_40[8] = FUN_0043f631((int *)(&DAT_004b2c50 + (local_44 & 0xff) * 0x24));
    local_40[9] = FUN_0043f67f((int *)(&DAT_004b2c50 + (local_44 & 0xff) * 0x24));
  }
  local_8 = GetDlgCtrlID(param_2);
  local_40[10] = 0;
  while( true ) {
    if (4 < local_40[10]) {
      return;
    }
    if (local_40[local_40[10]] == local_8) break;
    local_40[10] = local_40[10] + 1;
  }
  if (local_14[local_40[10]] < 4) {
    if (local_14[local_40[10]] < 3) {
      iVar1 = local_40[local_40[10] + 5];
      local_40[local_40[10] + 5] = local_58[local_40[10]];
      local_58[local_40[10]] = iVar1;
      local_c = 7;
    }
    else {
      local_c = 6;
      local_40[local_40[10] + 5] = 0;
    }
  }
  else {
    local_c = 8;
  }
  FUN_004613f3(local_78,0,0,0,0x26);
  GetClientRect(param_2,&local_88);
  FUN_00461448(local_78,local_58[local_40[10]],local_40[local_40[10] + 5],400);
  FUN_0046146f(local_78,param_1,&local_88,(char *)0x0,local_c);
  return;
}

