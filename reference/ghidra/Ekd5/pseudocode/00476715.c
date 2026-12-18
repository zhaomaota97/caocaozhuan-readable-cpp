/* Ghidra pseudocode, not original source. Address: 00476715 */

void __cdecl FUN_00476715(byte param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  byte *pbVar2;
  uint local_8;
  
  bVar1 = FUN_0040b922();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    local_8 = ((((uint)param_1 * 100) / 100) * 200) / 100;
    if (local_8 == 0) {
      local_8 = 1;
    }
    FUN_0047cae3(4);
    FUN_0041e5db();
    FUN_0047d1ca(7);
    FUN_0047d1f1(4,0x1f,0);
    if (param_1 < 0x10) {
      pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x40,0,4);
      FUN_0047d38d(8,8,pbVar2);
    }
    else {
      pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,0,0,4);
      FUN_0047d38d(8,8,pbVar2);
    }
    FUN_0047dbc3(0,0,local_8 - 1,7,2);
    if (param_1 < 0x55) {
      pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,0xc0,0,4);
      FUN_0047d38d(8,8,pbVar2);
    }
    else {
      pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x40,0,4);
      FUN_0047d38d(8,8,pbVar2);
    }
    FUN_0047dbc3(local_8,0,199,7,2);
    FUN_0047d1f1(4,0x1f,0);
    FUN_0041e5f6();
    FUN_0047cae3(0);
    FUN_00475fc7(&DAT_004b6a98,2);
  }
  return;
}

