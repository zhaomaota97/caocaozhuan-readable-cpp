/* Ghidra pseudocode, not original source. Address: 00432546 */

void FUN_00432546(void)

{
  byte *pbVar1;
  int local_14 [3];
  undefined4 local_8;
  
  FUN_0041e5db();
  pbVar1 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x28,0x280,400,pbVar1);
  local_14[0] = 100;
  local_14[2] = 0x1e4;
  local_14[1] = 0x82;
  local_8 = 0xc2;
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(local_14,0x10,0x20,&DAT_0048c8f4,0,1,0);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  FUN_0041e5db();
  local_14[0] = 0x2e;
  local_14[2] = 0x14e;
  local_14[1] = 0xc3;
  local_8 = 0x103;
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(local_14,0x20,0x40,&DAT_0048c900,0,1,0);
  FUN_0041e5f6();
  FUN_0041e5db();
  local_14[0] = 0x2e;
  local_14[2] = 0x14e;
  local_14[1] = 0x104;
  local_8 = 0x144;
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(local_14,0x20,0x40,&DAT_0048c914,0,1,0);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x50);
  FUN_0042c4e0();
  return;
}

