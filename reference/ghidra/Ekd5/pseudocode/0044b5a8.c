/* Ghidra pseudocode, not original source. Address: 0044b5a8 */

void FUN_0044b5a8(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  char *local_48;
  uint local_38;
  CHAR local_34 [16];
  uint local_24;
  undefined1 local_20;
  uint local_1c;
  char *local_18;
  tagRECT local_14;
  
  iVar1 = FUN_00455e44(0x4b4250);
  local_1c = CONCAT31(local_1c._1_3_,(char)(iVar1 / 0x30));
  iVar1 = FUN_00455e6b(0x4b4250);
  local_20 = (undefined1)(iVar1 / 0x30);
  if (param_3 == 0) {
    local_48 = &DAT_0048e19c;
  }
  else {
    local_48 = &DAT_0048e18c;
  }
  local_18 = local_48;
  FUN_00451cea(&DAT_004b4250,'\x1f');
  local_24 = local_24 & 0xffffff00;
  while ((local_24 & 0xff) < (local_1c & 0xff) / 2) {
    FUN_0047eac4();
    FUN_00453b48(&DAT_004b4250,(byte)local_24,0,1,local_20);
    FUN_0047eac4();
    FUN_00453b48(&DAT_004b4250,(char)local_1c - ((char)local_24 + '\x01'),0,1,local_20);
    local_24 = CONCAT31(local_24._1_3_,(byte)local_24 + '\x01');
  }
  if ((local_1c & 1) != 0) {
    FUN_0047eac4();
    FUN_00453b48(&DAT_004b4250,(byte)((local_1c & 0xff) / 2),0,1,local_20);
  }
  FUN_004745fe(&DAT_004b69b8,9);
  if ((local_1c & 0xff) * 0x30 < 0x3c0) {
    if ((local_1c & 0xff) * 0x30 < 0x2d0) {
      local_38 = 0x30;
    }
    else {
      local_38 = 0x40;
    }
  }
  else {
    local_38 = 0x40;
  }
  if (param_3 == 0) {
    GetClientRect(DAT_004b6a68,&local_14);
    FUN_0041e5db();
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_38,2,0x18,local_18,
                 1);
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_38,1,0x15,local_18,
                 1);
    FUN_0047d239(4,0x12,0);
    FUN_0041e9b4(&local_14.left,local_38 / 2,local_38,local_18,1,0,0);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,0x14);
    FUN_0042c4e0();
    local_14.top = local_14.top + local_38 * 4;
    wsprintfA(local_34,&DAT_0048e1bc,param_1);
    FUN_0041e5db();
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_38,2,0xad,local_34,
                 1);
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_38,1,0x25,local_34,
                 1);
    FUN_0047d239(4,0x43,0);
    FUN_0041e9b4(&local_14.left,local_38 / 2,local_38,local_34,1,0,0);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,0x14);
    FUN_0042c4e0();
    FUN_0042c646(0x1e);
    FUN_0044b046(&local_14.left,local_38,param_2);
  }
  else {
    GetClientRect(DAT_004b6a68,&local_14);
    FUN_0041e5db();
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_38,2,0x18,local_18,
                 1);
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_38,1,0x15,local_18,
                 1);
    FUN_0047d239(4,0x12,0);
    FUN_0041e9b4(&local_14.left,local_38 / 2,local_38,local_18,1,0,0);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,10);
    FUN_0042c4e0();
    local_14.top = local_14.top + local_38 * 4;
    FUN_0041e5db();
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_38,2,0xad,
                 &DAT_0048e1a8,1);
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_38,1,0x25,
                 &DAT_0048e1a8,1);
    FUN_0047d239(4,0x43,0);
    FUN_0041e9b4(&local_14.left,local_38 / 2,local_38,&DAT_0048e1a8,1,0,0);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,0x14);
    FUN_0042c4e0();
    FUN_0042c646(0x1e);
  }
  FUN_00451dab(0x4b4250);
  local_24 = CONCAT31(local_24._1_3_,local_20);
  while ((local_24 & 0xff) != 0) {
    FUN_0047eac4();
    FUN_00453b48(&DAT_004b4250,0,(char)local_24 - 1,(undefined1)local_1c,1);
    local_24 = CONCAT31(local_24._1_3_,(byte)local_24 + -1);
  }
  FUN_00453b13(&DAT_004b4250);
  return;
}

