/* Ghidra pseudocode, not original source. Address: 00432385 */

void FUN_00432385(void)

{
  byte *pbVar1;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  FUN_0041e5db();
  pbVar1 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x28,0x280,400,pbVar1);
  local_14 = 0x80;
  local_c = 0x200;
  local_10 = 100;
  local_8 = 0xa4;
  FUN_0041ecf8(0x80,100,0x200,0xa4,0x40,1,0x15,&DAT_0048c8d8,0);
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(&local_14,0x20,0x40,&DAT_0048c8d8,0,1,0);
  FUN_0041e5f6();
  FUN_0041e405();
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  FUN_0041e5db();
  local_14 = 0xb0;
  local_c = 0x1d0;
  local_10 = 0xdc;
  local_8 = 0x11c;
  FUN_0041ecf8(0xb0,0xdc,0x1d0,0x11c,0x40,3,0xac,&DAT_0048c8e8,0);
  FUN_0041ecf8(local_14,local_10,local_c,local_8,0x40,2,0x3a,&DAT_0048c8e8,0);
  FUN_0041ecf8(local_14,local_10,local_c,local_8,0x40,1,0x35,&DAT_0048c8e8,0);
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(&local_14,0x20,0x40,&DAT_0048c8e8,0,1,0);
  FUN_0041e5f6();
  return;
}

