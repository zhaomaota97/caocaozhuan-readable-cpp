/* Ghidra pseudocode, not original source. Address: 004089cb */

int __thiscall FUN_004089cb(void *this,uint param_1)

{
  byte bVar1;
  uint uVar2;
  byte bVar3;
  uint local_14;
  int local_c;
  uint local_8;
  
  local_c = 0;
  local_14 = *(byte *)((int)this + 0x2c) - 1;
  bVar1 = *(byte *)((int)this + 0x2b);
  if (bVar1 < 0x27) {
    bVar3 = bVar1 % 3;
    if (bVar3 != 0) {
      if (bVar3 != 1) {
        if (bVar3 != 2) {
          return 0;
        }
        if (0x1d < *(byte *)((int)this + 0x2c)) {
          local_8 = FUN_004095a0(&DAT_004abfa0 + (uint)(byte)(bVar1 - 1) * 0x1b,param_1);
          local_8 = local_8 & 0xff;
          if (param_1 < 5) {
            uVar2 = FUN_004072fc(this,param_1);
            local_8 = local_8 + (uVar2 & 0xff) >> 1;
          }
          local_c = local_8 * 0xf;
          local_14 = FUN_0047fa9e(local_14,0xf);
        }
      }
      if (0xe < local_14 + 1) {
        local_8 = FUN_004095a0(&DAT_004abfa0 + (*(byte *)((int)this + 0x2b) - 1) * 0x1b,param_1);
        local_8 = local_8 & 0xff;
        if (param_1 < 5) {
          uVar2 = FUN_004072fc(this,param_1);
          local_8 = local_8 + (uVar2 & 0xff) >> 1;
        }
        local_c = local_c + local_8 * 0xf;
        local_14 = FUN_0047fa9e(local_14,0xf);
      }
    }
    local_8 = FUN_004095a0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,param_1);
    local_8 = local_8 & 0xff;
    if (param_1 < 5) {
      uVar2 = FUN_004072fc(this,param_1);
      local_8 = local_8 + (uVar2 & 0xff) >> 1;
    }
    local_c = local_c + local_14 * local_8;
  }
  else {
    local_8 = FUN_004095a0(&DAT_004abfa0 + (uint)bVar1 * 0x1b,param_1);
    local_8 = local_8 & 0xff;
    if (param_1 < 5) {
      uVar2 = FUN_004072fc(this,param_1);
      local_8 = local_8 + (uVar2 & 0xff) >> 1;
    }
    local_c = local_14 * local_8;
  }
  return local_c;
}

