/* Ghidra pseudocode, not original source. Address: 00431504 */

void FUN_00431504(void)

{
  byte *pbVar1;
  int iVar2;
  int local_110;
  int local_108;
  int local_104;
  int local_100;
  int local_fc;
  int local_f8;
  uint local_f4;
  int local_f0;
  int local_ec;
  undefined4 local_e8;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_f4 = DAT_004b2b28;
  local_c = 0;
  local_ec = 0;
  local_8 = 0;
  local_110 = 0;
  while( true ) {
    FUN_0040bf56(&local_e8,local_f4 + 800);
    local_f4 = local_f4 + 1;
    if ((local_e8 & 0xff) == 0x3b) break;
    if (((local_e8 & 0xff) != 0x2f) || ((local_e8 >> 8 & 0xff) != 0x2f)) {
      if ((local_e8 & 0xff) == 0x25) {
        if ((local_ec != 0) && ((local_e8 >> 8 & 0xff) != 0x20)) {
          local_110 = local_110 + 1;
        }
        local_ec = local_ec + 1;
      }
      else {
        if ((local_c != 0) || (local_ec != 0)) {
          local_8 = local_8 + 1;
        }
        local_c = local_c + 1;
      }
    }
  }
  local_f0 = 0xf0 - ((uint)(local_c * 0x40 + local_ec * 0x20 + local_8 * 0x10 + local_110 * 0x20) >>
                    1);
  local_ec = 0;
  local_c = 0;
  FUN_0041e5db();
  pbVar1 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x28,0x280,400,pbVar1);
  do {
    if (local_f4 <= DAT_004b2b28) {
LAB_00431a35:
      FUN_0041e5f6();
      return;
    }
    FUN_0040bf56(&local_e8,DAT_004b2b28 + 800);
    if ((local_e8 & 0xff) == 0x3b) {
      DAT_004b2b28 = DAT_004b2b28 + 1;
      goto LAB_00431a35;
    }
    if (((local_e8 & 0xff) != 0x2f) || ((local_e8 >> 8 & 0xff) != 0x2f)) {
      if ((local_e8 & 0xff) == 0x25) {
        if ((local_ec != 0) && ((local_e8 >> 8 & 0xff) != 0x20)) {
          local_f0 = local_f0 + 0x20;
        }
        for (local_f8 = 0; *(char *)((int)&local_e8 + local_f8) != '\0'; local_f8 = local_f8 + 1) {
          *(undefined1 *)((int)&local_e8 + local_f8) =
               *(undefined1 *)((int)&local_e8 + local_f8 + 1);
        }
        iVar2 = FUN_0047fc5a((char *)&local_e8);
        local_1c = 0xd0;
        local_14 = iVar2 * 0x10 + 0xd0;
        local_18 = local_f0;
        local_10 = local_f0 + 0x20;
        local_104 = local_f0 + -1;
        local_fc = local_f0 + 0x1f;
        local_108 = 0xcf;
        local_100 = iVar2 * 0x10 + 0xcf;
        FUN_0047d239(4,0x15,0);
        FUN_0041e9b4(&local_108,0x10,0x20,(char *)&local_e8,0,1,0);
        FUN_0047d239(4,0x12,0);
        FUN_0041e9b4(&local_1c,0x10,0x20,(char *)&local_e8,0,1,0);
        local_ec = local_ec + 1;
        local_f0 = local_f0 + 0x20;
      }
      else {
        if ((local_c != 0) || (local_ec != 0)) {
          local_f0 = local_f0 + 0x10;
        }
        iVar2 = FUN_0047fc5a((char *)&local_e8);
        local_1c = 0xf0;
        local_100 = iVar2 * 0x20 + 0xf0;
        local_18 = local_f0;
        local_10 = local_f0 + 0x40;
        local_108 = 0xf0;
        local_104 = local_f0 + 1;
        local_fc = local_f0 + 0x41;
        local_14 = local_100;
        FUN_0047d239(4,0x18,0);
        FUN_0041e9b4(&local_108,0x20,0x40,(char *)&local_e8,0,1,0);
        local_104 = local_18;
        local_fc = local_10;
        local_108 = local_1c + -1;
        local_100 = local_14 + -1;
        FUN_0047d239(4,0x15,0);
        FUN_0041e9b4(&local_108,0x20,0x40,(char *)&local_e8,0,1,0);
        FUN_0047d239(4,0x12,0);
        FUN_0041e9b4(&local_1c,0x20,0x40,(char *)&local_e8,0,1,0);
        local_f0 = local_f0 + 0x40;
      }
    }
    DAT_004b2b28 = DAT_004b2b28 + 1;
  } while( true );
}

