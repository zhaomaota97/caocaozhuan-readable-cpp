/* Ghidra pseudocode, not original source. Address: 00411db9 */

undefined4 __cdecl FUN_00411db9(void *param_1)

{
  bool bVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  byte bVar4;
  byte local_824 [1024];
  byte local_424 [4];
  uint local_420;
  ushort local_41c;
  undefined1 local_41a [1022];
  byte *local_1c;
  byte *local_18;
  ushort *local_14;
  uint local_10;
  undefined4 local_c;
  BOOL local_8;
  
  local_424[0] = 0x31;
  local_424[1] = 0x32;
  local_424[2] = 0x33;
  local_420 = 0;
  local_10 = local_10 & 0xffffff00;
  local_18 = (byte *)FUN_004183f7(param_1,5);
  if (local_18 == (byte *)0x80000000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,2);
    local_c = CONCAT22(local_c._2_2_,(short)uVar3);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      if ((uVar3 & 0xffff) == 0xffff) {
        local_c = (uint)local_c._2_2_ << 0x10;
      }
      FUN_004179a5(local_824,local_18);
      local_1c = local_824;
      local_14 = &local_41c;
      do {
        *(byte *)local_14 = local_424[local_10 & 0xff];
        local_14 = (ushort *)((int)local_14 + 1);
        *(byte *)local_14 = 0x2e;
        local_14 = (ushort *)((int)local_14 + 1);
        while (*(byte *)local_14 = *local_1c, (byte)*local_14 != 0) {
          if ((byte)*local_14 == 10) {
            local_14 = (ushort *)((int)local_14 + 1);
            local_1c = local_1c + 1;
            break;
          }
          local_14 = (ushort *)((int)local_14 + 1);
          local_1c = local_1c + 1;
        }
        if (*local_1c == 0) goto LAB_00411f12;
        bVar4 = (char)local_10 + 1;
        local_10 = CONCAT31(local_10._1_3_,bVar4);
      } while (bVar4 < 3);
      *(byte *)local_14 = 0;
LAB_00411f12:
      bVar1 = FUN_0040b922();
      if (CONCAT31(extraout_var,bVar1) != 0) {
        local_8 = IsWindowVisible(DAT_004b5fd8);
        FUN_00449d96();
        SetActiveWindow(DAT_004b6a68);
      }
      local_420 = FUN_0042de12(&local_41c,local_c & 0xffff);
      local_420 = local_420 & 0xff;
      FUN_004184eb(param_1,local_420 + 1);
      bVar1 = FUN_0040b922();
      if ((CONCAT31(extraout_var_00,bVar1) != 0) && (local_8 == 0)) {
        ShowWindow(DAT_004b5fd8,0);
        SetActiveWindow(DAT_004b6a68);
      }
      uVar2 = 1;
    }
  }
  return uVar2;
}

