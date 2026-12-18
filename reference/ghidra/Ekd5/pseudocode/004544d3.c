/* Ghidra pseudocode, not original source. Address: 004544d3 */

void __thiscall FUN_004544d3(void *this,byte *param_1)

{
  byte bVar1;
  undefined1 local_14;
  undefined1 local_10;
  uint local_c;
  uint local_8;
  
  local_c = (uint)*param_1 - *(int *)((int)this + 4) / 0x30;
  local_8 = (uint)param_1[1] - *(int *)((int)this + 8) / 0x30;
  if ((int)local_c < 0) {
    return;
  }
  if (*(int *)((int)this + 0x14) / 0x30 <= (int)local_c) {
    return;
  }
  if ((int)local_8 < 0) {
    return;
  }
  if (*(int *)((int)this + 0x18) / 0x30 <= (int)local_8) {
    return;
  }
  *(byte *)((int)this + 0x54) = (byte)local_c;
  *(byte *)((int)this + 0x55) = (byte)local_8;
  bVar1 = *(byte *)((int)this + 0x61);
  if (bVar1 != 0) {
    if (bVar1 < 3) {
      bVar1 = FUN_0047fad0((byte)local_c,1);
      local_c = (uint)bVar1;
      bVar1 = FUN_0047fad0((byte)local_8,1);
      local_8 = (uint)bVar1;
      local_14 = 3;
      local_10 = 3;
      goto LAB_004545fd;
    }
    if (bVar1 == 3) {
      bVar1 = FUN_0047fad0((byte)local_c,2);
      local_c = (uint)bVar1;
      bVar1 = FUN_0047fad0((byte)local_8,2);
      local_8 = (uint)bVar1;
      local_14 = 5;
      local_10 = 5;
      goto LAB_004545fd;
    }
  }
  local_14 = 1;
  local_10 = 1;
LAB_004545fd:
  FUN_00453b48(this,(byte)local_c,(byte)local_8,local_10,local_14);
  return;
}

