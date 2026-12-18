/* Ghidra pseudocode, not original source. Address: 00407fe7 */

void __thiscall FUN_00407fe7(void *this,char param_1,int param_2)

{
  char cVar1;
  uint uVar2;
  byte local_38;
  undefined1 local_30 [24];
  uint local_18;
  uint local_14;
  undefined1 local_10 [8];
  uint local_8;
  
  local_30[0] = 0;
  local_30[1] = 1;
  local_30[2] = 2;
  local_30[3] = 3;
  local_30[4] = 4;
  local_30[5] = 5;
  local_30[6] = 6;
  local_30[7] = 7;
  local_30[8] = 8;
  local_30[9] = 9;
  local_30[10] = 10;
  local_30[0xb] = 0xb;
  local_30[0xc] = 0xc;
  local_30[0xd] = 0xd;
  local_30[0xe] = 0xe;
  local_30[0xf] = 0xf;
  local_30[0x10] = 0x10;
  local_30[0x11] = 0x11;
  local_30[0x12] = 0x12;
  local_30[0x13] = 0x13;
  local_30[0x14] = 0x14;
  local_10[0] = 0x26;
  local_10[1] = 0x27;
  local_10[2] = 0x28;
  local_10[3] = 0x29;
  local_10[4] = 0x2a;
  local_10[5] = 0x2b;
  if (*(byte *)((int)this + 0x2c) / 0xc < 3) {
    local_38 = *(byte *)((int)this + 0x2c) / 0xc;
  }
  else {
    local_38 = 2;
  }
  local_18 = CONCAT31(local_18._1_3_,local_38);
  if (*(byte *)((int)this + 0x2c) < 0x24) {
    local_14 = CONCAT31(local_14._1_3_,(char)((uint)*(byte *)((int)this + 0x2c) % 0xc >> 2) + '\x01'
                       );
  }
  else {
    local_14 = CONCAT31(local_14._1_3_,3);
  }
  if (param_2 != 0) {
    cVar1 = FUN_0047fad0((byte)local_14,1);
    local_14 = CONCAT31(local_14._1_3_,cVar1);
    if (cVar1 == '\0') {
      if ((local_18 & 0xff) == 0) {
        local_14 = CONCAT31(local_14._1_3_,1);
        local_18 = local_18 & 0xffffff00;
      }
      else {
        local_14 = CONCAT31(local_14._1_3_,3);
        cVar1 = FUN_0047fad0((byte)local_18,1);
        local_18 = CONCAT31(local_18._1_3_,cVar1);
      }
    }
  }
  if (param_1 == '\0') {
    local_8 = (uint)local_8._1_3_ << 8;
    while (((local_8 & 0xff) < 0xe &&
           (uVar2 = FUN_004095c0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,
                                 local_8 & 0xff), (uVar2 & 0xff) == 0))) {
      local_8 = CONCAT31(local_8._1_3_,(char)local_8 + '\x01');
    }
    if ((local_8 & 0xff) < 0xe) {
      *(undefined1 *)((int)this + 0x2e) = local_30[(local_18 & 0xff) + ((local_8 & 0xff) / 2) * 3];
      *(byte *)((int)this + 0x2f) = (byte)local_14;
      *(byte *)((int)this + 0x30) = (-((local_14 & 0xff) < 3) & 1U) - 1;
    }
  }
  else if (param_1 == '\x01') {
    local_8 = CONCAT31(local_8._1_3_,0xe);
    while (((local_8 & 0xff) < 0x12 &&
           (uVar2 = FUN_004095c0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,
                                 local_8 & 0xff), (uVar2 & 0xff) == 0))) {
      local_8 = CONCAT31(local_8._1_3_,(char)local_8 + '\x01');
    }
    if ((local_8 & 0xff) < 0x12) {
      *(undefined1 *)((int)this + 0x31) =
           local_10[(local_18 & 0xff) + ((int)((local_8 & 0xff) - 0xe) / 2) * 3];
      *(byte *)((int)this + 0x32) = (byte)local_14;
      *(byte *)((int)this + 0x33) = (-((local_14 & 0xff) < 3) & 1U) - 1;
    }
  }
  return;
}

