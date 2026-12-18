/* Ghidra pseudocode, not original source. Address: 00454b7e */

void __thiscall FUN_00454b7e(void *this,int param_1,int param_2,char param_3)

{
  BOOL BVar1;
  undefined4 local_14;
  undefined4 local_10;
  
  local_10 = param_1;
  local_14 = param_2;
  if (param_3 == '\x01') {
    local_10 = param_1 - ((int)(*(int *)((int)this + 0x14) +
                               (*(int *)((int)this + 0x14) >> 0x1f & 0xfU)) >> 4);
    local_14 = param_2 - ((int)(*(int *)((int)this + 0x18) +
                               (*(int *)((int)this + 0x18) >> 0x1f & 0xfU)) >> 4);
    if (local_10 < 0) {
      local_10 = 0;
    }
    if (local_14 < 0) {
      local_14 = 0;
    }
    if ((int)((uint)DAT_004b422c * 3) <
        local_10 +
        ((int)(*(int *)((int)this + 0x14) + (*(int *)((int)this + 0x14) >> 0x1f & 0xfU)) >> 4)) {
      local_10 = (uint)DAT_004b422c * 3 -
                 ((int)(*(int *)((int)this + 0x14) + (*(int *)((int)this + 0x14) >> 0x1f & 0xfU)) >>
                 4);
    }
    if ((int)((uint)DAT_004b422d * 3) <
        local_14 +
        ((int)(*(int *)((int)this + 0x18) + (*(int *)((int)this + 0x18) >> 0x1f & 0xfU)) >> 4)) {
      local_14 = (uint)DAT_004b422d * 3 -
                 ((int)(*(int *)((int)this + 0x18) + (*(int *)((int)this + 0x18) >> 0x1f & 0xfU)) >>
                 4);
    }
  }
  if ((*(int *)((int)this + 4) != local_10 * 0x30) || (*(int *)((int)this + 8) != local_14 * 0x30))
  {
    FUN_0041e5db();
    *(int *)((int)this + 4) = local_10 * 0x30;
    *(int *)((int)this + 8) = local_14 * 0x30;
    FUN_00453b13(this);
    FUN_0041e5f6();
  }
  BVar1 = IsWindowVisible(DAT_004b5fd8);
  if (BVar1 != 0) {
    FUN_0044a6db(0x4b3d08);
  }
  return;
}

