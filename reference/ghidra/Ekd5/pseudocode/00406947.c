/* Ghidra pseudocode, not original source. Address: 00406947 */

uint __fastcall FUN_00406947(ushort *param_1)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 extraout_var;
  byte local_40 [56];
  uint local_8;
  
  local_40[0] = 5;
  local_40[1] = 5;
  local_40[2] = 5;
  local_40[3] = 0;
  local_40[4] = 1;
  local_40[5] = 2;
  local_40[6] = 6;
  local_40[7] = 7;
  local_40[8] = 8;
  local_40[9] = 3;
  local_40[10] = 4;
  local_40[0xb] = 5;
  local_40[0xc] = 9;
  local_40[0xd] = 10;
  local_40[0xe] = 0xb;
  local_40[0xf] = 0x12;
  local_40[0x10] = 0x13;
  local_40[0x11] = 0x14;
  local_40[0x12] = 0xc;
  local_40[0x13] = 0xd;
  local_40[0x14] = 0xe;
  local_40[0x15] = 0xf;
  local_40[0x16] = 0x10;
  local_40[0x17] = 0x11;
  local_40[0x18] = 0x15;
  local_40[0x19] = 0x16;
  local_40[0x1a] = 0x17;
  local_40[0x1b] = 0x18;
  local_40[0x1c] = 0x19;
  local_40[0x1d] = 0x1a;
  local_40[0x1e] = 0x1b;
  local_40[0x1f] = 0x1c;
  local_40[0x20] = 0x1d;
  local_40[0x21] = 0x17;
  local_40[0x22] = 0x17;
  local_40[0x23] = 0x17;
  local_40[0x24] = 0xe;
  local_40[0x25] = 0xe;
  local_40[0x26] = 0xe;
  local_40[0x27] = 0x21;
  local_40[0x28] = 0x22;
  local_40[0x29] = 0x20;
  local_40[0x2a] = 0x1f;
  local_40[0x2b] = 0x1e;
  local_40[0x2c] = 0x17;
  local_40[0x2d] = 0x17;
  local_40[0x2e] = 0x27;
  local_40[0x2f] = 0x23;
  local_40[0x30] = 0x24;
  local_40[0x31] = 0x25;
  local_40[0x32] = 0x26;
  local_40[0x33] = 0x44;
  local_40[0x34] = 0x45;
  uVar3 = FUN_00409500(param_1);
  cVar1 = FUN_00406a75(CONCAT22(extraout_var,uVar3));
  local_8 = CONCAT31(local_8._1_3_,cVar1);
  if (cVar1 == -1) {
    if (*(byte *)((int)param_1 + 0x2b) < 0x35) {
      bVar2 = FUN_00406610((int)param_1);
      local_8 = (uint)local_40[bVar2];
    }
    else {
      local_8 = 0x45;
    }
  }
  return local_8 & 0xff;
}

