/* Ghidra pseudocode, not original source. Address: 0044ac28 */

void __thiscall FUN_0044ac28(void *this,byte param_1,int param_2,int param_3)

{
  int iVar1;
  CHAR local_3c [16];
  int local_2c;
  uint local_28;
  undefined1 local_24;
  uint local_20;
  undefined *local_1c [2];
  tagRECT local_14;
  
  iVar1 = FUN_00455e44(0x4b4250);
  local_20 = CONCAT31(local_20._1_3_,(char)(iVar1 / 0x30));
  iVar1 = FUN_00455e6b(0x4b4250);
  local_24 = (undefined1)(iVar1 / 0x30);
  local_1c[0] = &DAT_0048e154;
  local_1c[1] = &DAT_0048e160;
  FUN_00451cea(&DAT_004b4250,(-(param_2 != 0) & 0x12U) + 0x2d);
  if (param_2 == 0) {
    local_28 = (uint)local_28._1_3_ << 8;
    while ((local_28 & 0xff) < (local_20 & 0xff)) {
      FUN_0047eac4();
      FUN_00453b48(&DAT_004b4250,(byte)local_28,0,1,local_24);
      local_28 = CONCAT31(local_28._1_3_,(byte)local_28 + '\x01');
    }
  }
  else {
    local_28 = CONCAT31(local_28._1_3_,(undefined1)local_20);
    while ((local_28 & 0xff) != 0) {
      FUN_0047eac4();
      FUN_00453b48(&DAT_004b4250,(char)local_28 - 1,0,1,local_24);
      local_28 = CONCAT31(local_28._1_3_,(byte)local_28 + -1);
    }
  }
  if ((local_20 & 0xff) * 0x30 < 0x3c0) {
    if ((local_20 & 0xff) * 0x30 < 0x2d0) {
      local_2c = 0x30;
    }
    else {
      local_2c = 0x40;
    }
  }
  else {
    local_2c = 0x40;
  }
  GetClientRect(DAT_004b6a68,&local_14);
  FUN_0041e5db();
  FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_2c,2,
               (-(uint)(param_2 != 0) & 0x10) + 0x2a,local_1c[param_2 != 0],1);
  FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_2c,1,
               (-(uint)(param_2 != 0) & 0x11) + 0x24,local_1c[param_2 != 0],1);
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(&local_14.left,local_2c / 2,local_2c,local_1c[param_2 != 0],1,0,0);
  FUN_0041e5f6();
  if (param_2 == 0) {
    FUN_00403340(&DAT_004b1b18,10);
    FUN_0042c4e0();
    local_14.top = local_14.top + 0x10 + local_2c * 2;
    if (param_1 < *(byte *)((int)this + 3)) {
      wsprintfA(local_3c,&DAT_0048e178,param_1);
    }
    else {
      wsprintfA(local_3c,&DAT_0048e16c);
    }
    FUN_0041e5db();
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_2c,2,0x1f,local_3c,
                 1);
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_2c,1,0x18,local_3c,
                 1);
    FUN_0047d239(4,0x12,0);
    FUN_0041e9b4(&local_14.left,local_2c / 2,local_2c,local_3c,1,0,0);
    FUN_0041e5f6();
  }
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  if (param_3 == 0) {
    local_28 = local_28 & 0xffffff00;
    while ((local_28 & 0xff) < 0x73) {
      FUN_00406690(&DAT_004b2c50 + (local_28 & 0xff) * 0x24,6);
      local_28 = CONCAT31(local_28._1_3_,(byte)local_28 + '\x01');
    }
  }
  FUN_0044a88a((int)this);
  FUN_00451dab(0x4b4250);
  if (param_2 == 0) {
    local_28 = (uint)local_28._1_3_ << 8;
    while ((local_28 & 0xff) < (local_20 & 0xff)) {
      FUN_0047eac4();
      FUN_00453b48(&DAT_004b4250,(byte)local_28,0,1,local_24);
      local_28 = CONCAT31(local_28._1_3_,(byte)local_28 + '\x01');
    }
  }
  else {
    local_28 = CONCAT31(local_28._1_3_,(undefined1)local_20);
    while ((local_28 & 0xff) != 0) {
      FUN_0047eac4();
      FUN_00453b48(&DAT_004b4250,(char)local_28 - 1,0,1,local_24);
      local_28 = CONCAT31(local_28._1_3_,(byte)local_28 + -1);
    }
  }
  return;
}

