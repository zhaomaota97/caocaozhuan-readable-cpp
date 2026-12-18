/* Ghidra pseudocode, not original source. Address: 00473202 */

void FUN_00473202(byte *param_1,HGLOBAL param_2,int param_3,int param_4,int param_5,int param_6)

{
  byte *pbVar1;
  byte bVar2;
  HGLOBAL local_10;
  byte *local_c;
  
  bVar2 = (-(param_5 != 0) & 0x95U) + 0x83;
  FUN_0041e5db();
  FUN_0047cae3(param_6);
  FUN_0047d1ca(7);
  FUN_0047d1f1(4,0x1f,0);
  for (local_10 = param_2; local_10 < (HGLOBAL)((int)param_2 + param_4);
      local_10 = (HGLOBAL)((int)local_10 + 0x30)) {
    for (local_c = param_1; local_c < param_1 + param_3; local_c = local_c + 0x30) {
      pbVar1 = (byte *)FUN_0047fa40(&DAT_004aeb50,(-(uint)(param_5 != 0) & 0x1e00) + 0x18dc0,0,4);
      FUN_0047e09b(local_c,local_10,0x30,0x30,pbVar1);
    }
  }
  if (param_6 == 0) {
    for (local_10 = (HGLOBAL)0x0; local_10 < 3; local_10 = (HGLOBAL)((int)local_10 + 1)) {
      FUN_0047d1f1(4,(uint)bVar2 + (int)local_10 * 2,0);
      FUN_0047d4be((int)(param_1 + (int)local_10),(int)param_2 + (int)local_10 + param_4,
                   (int)(param_1 + param_3),(int)param_2 + (int)local_10 + param_4,0xffff);
      FUN_0047d4be((int)(param_1 + (int)local_10 + param_3),(int)param_2 + (int)local_10,
                   (int)(param_1 + (int)local_10 + param_3),(int)param_2 + param_4 + 2,0xffff);
    }
  }
  else {
    for (local_10 = (HGLOBAL)0x0; local_10 < 3; local_10 = (HGLOBAL)((int)local_10 + 1)) {
      FUN_0047d1f1(4,(uint)bVar2 + (int)local_10 * 2,0);
      FUN_0047d4be((int)param_1,(int)param_2 + (int)local_10 + param_4,(int)(param_1 + param_3),
                   (int)param_2 + (int)local_10 + param_4,0xffff);
      FUN_0047d4be((int)(param_1 + (int)local_10 + param_3),(int)param_2,
                   (int)(param_1 + (int)local_10 + param_3),(int)param_2 + param_4 + 2,0xffff);
    }
  }
  FUN_0047d1f1(4,(uint)(byte)((-(param_5 != 0) & 0x93U) + 0x80),0);
  FUN_0047d4be((int)param_1,(int)param_2 + -1,(int)(param_1 + param_3),(int)param_2 + -1,0xffff);
  FUN_0047d4be((int)(param_1 + -1),(int)param_2 + -1,(int)(param_1 + -1),(int)param_2 + param_4,
               0xffff);
  FUN_0047d1f1(4,0x1f,0);
  FUN_0047cae3(0);
  FUN_0041e5f6();
  return;
}

