/* Ghidra pseudocode, not original source. Address: 004391dc */

undefined4 __thiscall FUN_004391dc(void *this,byte *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined4 extraout_EDX;
  undefined4 uVar4;
  uint local_ac;
  uint local_a4;
  byte *local_a0;
  byte *local_9c;
  uint local_90;
  uint local_8c;
  uint local_84;
  byte *local_7c;
  byte local_78 [116];
  
  local_8c = 0;
  DAT_004b2c2c = 0xff;
  DAT_004b2c40 = 0xff;
  for (local_84 = 0; local_84 < 0x74; local_84 = local_84 + 1) {
    local_78[local_84] = 0xff;
  }
  for (local_7c = &DAT_004ac7ac; *local_7c != 0xff; local_7c = local_7c + 1) {
    bVar1 = FUN_00418c90((int)(&DAT_004af4c0 + (uint)*local_7c * 0x46));
    uVar3 = FUN_00439576(*local_7c);
    if ((uVar3 & 0xff) != 2) {
      local_90 = 0;
      if (bVar1 == 0xff) {
        bVar1 = FUN_00425b50((int)(&DAT_004af4c0 + (uint)*local_7c * 0x46));
        uVar2 = FUN_00439522(*local_7c);
        uVar4 = CONCAT31((int3)((uint)extraout_EDX >> 8),uVar2);
        for (local_9c = FUN_00435b3e(this,uVar4,*(undefined2 *)param_1,uVar4,bVar1,local_78,0xff,
                                     0xff); *local_9c != 0xff; local_9c = local_9c + 1) {
          FUN_00435991(param_1);
          uVar3 = FUN_004395ae(this,*local_9c,*local_7c);
          local_90 = local_90 + uVar3;
          if ((local_90 != 0) && (*local_9c == *(byte *)((int)this + 8))) {
            local_90 = local_90 + 10;
          }
        }
        if (local_8c < local_90) {
          local_8c = local_90 & 0xff;
          DAT_004b2c2c = 0xff;
          DAT_004b2c40 = *local_7c;
        }
      }
      else {
        FUN_00436586(this,param_1,(uint)(bVar1 | 0x80),(byte)uVar3 | 0x80,'\0');
        for (local_a0 = &DAT_004ac748; *local_a0 != 0xff; local_a0 = local_a0 + 1) {
          FUN_00435991(param_1);
          local_ac = FUN_004395ae(this,*local_a0,*local_7c);
          if (0xff < (int)local_ac) {
            local_ac = 0xff;
          }
          local_a4 = local_ac;
          if ((local_ac != 0) && (*local_a0 == *(byte *)((int)this + 8))) {
            local_a4 = local_ac + 10;
          }
          if (local_8c < local_a4) {
            local_8c = local_a4 & 0xff;
            DAT_004b2c2c = *local_a0;
            DAT_004b2c40 = *local_7c;
          }
        }
      }
    }
  }
  return CONCAT31((int3)((uint)local_7c >> 8),(undefined1)local_8c);
}

