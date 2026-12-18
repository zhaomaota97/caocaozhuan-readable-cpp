/* Ghidra pseudocode, not original source. Address: 0040f548 */

undefined4 __thiscall FUN_0040f548(void *this,int param_1,int param_2,uint param_3,int param_4)

{
  byte bVar1;
  uint uVar2;
  uint local_1a0;
  int local_19c;
  int local_198;
  byte local_194;
  byte local_190 [128];
  int local_110;
  int local_10c;
  int local_108;
  ushort local_104 [64];
  byte local_84 [128];
  
  local_110 = 1;
  if ((param_3 < 0x30) || (0x39 < param_3)) {
    if ((*(byte *)this & 0x20) == 0) {
      if (param_3 < 0x200) {
        local_108 = 1;
        FUN_0047e79b(param_3,local_84);
      }
      else {
        local_108 = 2;
        FUN_0047e698(param_3,local_84);
      }
    }
    else {
      local_108 = 2;
    }
  }
  else {
    FUN_0047fcfd((undefined4 *)(&DAT_0048b2a8 + (param_3 - 0x30) * 0x10),(undefined4 *)local_84,0x10
                );
    local_110 = 0;
    local_108 = 1;
  }
  if (local_110 == 1) {
    FUN_0040f941(local_84,local_108);
  }
  local_10c = 0x10;
  if (*(int *)((int)this + 0x34) != 0) {
    FUN_0040f279((undefined4 *)local_84,local_104,local_108);
    FUN_0047d239(4,*(uint *)((int)this + 0x20),0);
    FUN_0047e382((byte *)(param_1 << 3),param_2,local_108 << 3,local_10c,(byte *)local_104);
  }
  if (*(char *)((int)this + 2) == '\0') {
    if (param_4 == 0) {
      FUN_0047d239((uint)*(byte *)this,(uint)*(byte *)((int)this + 1),0);
      FUN_0047e382((byte *)(param_1 << 3),param_2,local_108 << 3,local_10c,local_84);
    }
    else {
      for (local_198 = 0; local_198 < 0x20; local_198 = local_198 + 1) {
        for (local_19c = 0; local_19c < 2; local_19c = local_19c + 1) {
          for (local_1a0 = 7; -1 < (int)local_1a0; local_1a0 = local_1a0 - 1) {
            uVar2 = (int)local_1a0 >> 0x1f;
            if (((local_1a0 ^ uVar2) - uVar2 & 3 ^ uVar2) - uVar2 == 3) {
              local_194 = 0;
            }
            if (((int)(uint)local_84[local_19c + (local_198 / 2) * 2] >> ((byte)local_1a0 & 0x1f) &
                1U) != 0) {
              bVar1 = (byte)((int)local_1a0 >> 0x1f);
              local_194 = local_194 |
                          (byte)(3 << (((((byte)local_1a0 ^ bVar1) - bVar1 & 3 ^ bVar1) - bVar1) *
                                       '\x02' & 0x1f));
            }
            if (((local_1a0 ^ uVar2) - uVar2 & 3 ^ uVar2) == uVar2) {
              local_190[local_198 * 4 +
                        local_19c * 2 + (uint)((int)(local_1a0 + (uVar2 & 3)) >> 2 != 1)] =
                   local_194;
            }
          }
        }
      }
      FUN_0047d239((uint)*(byte *)this,(uint)*(byte *)((int)this + 1),0);
      FUN_0047e382((byte *)(param_1 << 3),param_2,0x20,0x20,local_190);
    }
    FUN_0047d239((uint)*(byte *)this,(uint)*(byte *)((int)this + 1),0);
    FUN_0047e382((byte *)(param_1 << 3),param_2,local_108 << 3,local_10c,local_84);
  }
  else {
    FUN_0047d239(0,(uint)*(byte *)((int)this + 1),(uint)*(byte *)((int)this + 2));
    FUN_0047e382((byte *)(param_1 << 3),param_2,local_108 << 3,local_10c,local_84);
  }
  FUN_0047d239((uint)*(byte *)this,(uint)*(byte *)((int)this + 1),(uint)*(byte *)((int)this + 2));
  return 0;
}

