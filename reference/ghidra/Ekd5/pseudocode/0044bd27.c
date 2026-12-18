/* Ghidra pseudocode, not original source. Address: 0044bd27 */

void __thiscall FUN_0044bd27(void *this,char *param_1)

{
  int iVar1;
  uint local_48;
  char local_40 [32];
  uint local_20;
  uint local_1c;
  uint local_18;
  tagRECT local_14;
  
  iVar1 = FUN_00455e44(0x4b4250);
  local_18 = CONCAT31(local_18._1_3_,(char)(iVar1 / 0x30));
  iVar1 = FUN_00455e6b(0x4b4250);
  local_1c = CONCAT31(local_1c._1_3_,(char)(iVar1 / 0x30));
  FUN_00451cea(&DAT_004b4250,'\x1f');
  local_20 = local_20 & 0xffffff00;
  while ((local_20 & 0xff) < (local_1c & 0xff)) {
    FUN_0047eac4();
    FUN_00453b48(&DAT_004b4250,0,(byte)local_20,(undefined1)local_18,1);
    local_20 = CONCAT31(local_20._1_3_,(byte)local_20 + '\x01');
  }
  if ((local_18 & 0xff) * 0x30 < 0x3c0) {
    if ((local_18 & 0xff) * 0x30 < 0x2d0) {
      local_48 = 0x20;
    }
    else {
      local_48 = 0x30;
    }
  }
  else {
    local_48 = 0x40;
  }
  GetClientRect(DAT_004b6a68,&local_14);
  local_14.top = local_14.top + 0x48;
  local_14.bottom = local_14.top + local_48;
  FUN_0041e5db();
  FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_48,2,0x2a,
               &DAT_0048e1d4,0);
  FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_48,1,0x28,
               &DAT_0048e1d4,0);
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(&local_14.left,local_48 / 2,local_48,&DAT_0048e1d4,0,0,0);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  do {
    if (*param_1 == '\0') {
      local_14.top = local_14.top + 0x40 + local_48;
      local_14.bottom = local_14.bottom + 0x40 + local_48;
      wsprintfA(local_40,&DAT_0048e1e0,(uint)*(byte *)((int)this + 3));
      FUN_0041e5db();
      FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_48,2,0x1f,
                   local_40,0);
      FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_48,1,0x18,
                   local_40,0);
      FUN_0047d239(4,0x12,0);
      FUN_0041e9b4(&local_14.left,local_48 / 2,local_48,local_40,0,0,0);
      FUN_0041e5f6();
      FUN_00403340(&DAT_004b1b18,0x14);
      FUN_0042c4e0();
      FUN_0042c646(0x14);
      FUN_00451dab(0x4b4250);
      local_20 = local_20 & 0xffffff00;
      while ((local_20 & 0xff) < (local_1c & 0xff)) {
        FUN_0047eac4();
        FUN_00453b48(&DAT_004b4250,0,(byte)local_20,(undefined1)local_18,1);
        local_20 = CONCAT31(local_20._1_3_,(byte)local_20 + '\x01');
      }
      FUN_00453b13(&DAT_004b4250);
      return;
    }
    local_20 = local_20 & 0xffffff00;
    while ((local_20 & 0xff) < 0x1e) {
      if ((local_20 & 0xff) < 2) {
        local_40[local_20 & 0xff] = ' ';
      }
      else {
        if (*param_1 == '\0') break;
        if (*param_1 == '\n') {
          param_1 = param_1 + 1;
          break;
        }
        local_40[local_20 & 0xff] = *param_1;
        param_1 = param_1 + 1;
      }
      local_20 = CONCAT31(local_20._1_3_,(byte)local_20 + '\x01');
    }
    local_40[local_20 & 0xff] = '\0';
    local_14.top = local_14.top + 0x10 + local_48;
    local_14.bottom = local_14.bottom + 0x10 + local_48;
    FUN_0041e5db();
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_48,2,0x18,local_40,
                 0);
    FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_48,1,0x15,local_40,
                 0);
    FUN_0047d239(4,0x12,0);
    FUN_0041e9b4(&local_14.left,local_48 / 2,local_48,local_40,0,0,0);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,0x14);
    FUN_0042c4e0();
  } while( true );
}

