/* Ghidra pseudocode, not original source. Address: 0041688b */

/* WARNING: Removing unreachable block (ram,0x004169d3) */

undefined4 __cdecl FUN_0041688b(void *param_1)

{
  byte bVar1;
  bool bVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined3 extraout_var;
  int iVar10;
  undefined3 extraout_var_00;
  byte local_4c;
  undefined1 local_48;
  undefined1 local_44;
  byte local_40;
  undefined1 local_3b;
  undefined1 local_3a;
  byte local_39;
  undefined1 local_30;
  byte local_2c;
  undefined1 local_28;
  uint local_24;
  byte local_1c [4];
  undefined4 local_18;
  byte local_14 [4];
  uint local_10;
  uint local_c;
  uint local_8;
  
  local_10 = FUN_004183f7(param_1,4);
  if (local_10 == 0x80000000) {
    uVar4 = 5;
  }
  else {
    uVar5 = FUN_004183f7(param_1,0x17);
    if ((uVar5 & 0xffff) == 0x8000) {
      uVar4 = 5;
    }
    else {
      uVar6 = FUN_004183f7(param_1,0x49);
      if ((uVar6 & 0xffff) == 0x8000) {
        uVar4 = 5;
      }
      else {
        uVar7 = FUN_004183f7(param_1,0x17);
        if ((uVar7 & 0xffff) == 0x8000) {
          uVar4 = 5;
        }
        else {
          uVar8 = FUN_004183f7(param_1,0x49);
          local_8 = CONCAT22(local_8._2_2_,(short)uVar8);
          if ((uVar8 & 0xffff) == 0x8000) {
            uVar4 = 5;
          }
          else {
            uVar8 = FUN_004183f7(param_1,0x17);
            if ((uVar8 & 0xffff) == 0x8000) {
              uVar4 = 5;
            }
            else {
              uVar9 = FUN_004183f7(param_1,0x49);
              local_c = CONCAT22(local_c._2_2_,(short)uVar9);
              if ((uVar9 & 0xffff) == 0x8000) {
                uVar4 = 5;
              }
              else {
                uVar9 = FUN_004183f7(param_1,0x26);
                local_18 = CONCAT22(local_18._2_2_,(short)uVar9);
                if ((uVar9 & 0xffff) == 0x8000) {
                  uVar4 = 5;
                }
                else {
                  if ((uVar9 & 0xffff) == 0xffff) {
                    local_18 = (uint)local_18._2_2_ << 0x10;
                  }
                  bVar1 = FUN_004065d0(0x4a1b68);
                  iVar10 = (uint)bVar1 * 100 + 700 + local_10;
                  if ((uVar5 & 0xffff) == 0xffff) {
                    local_39 = 0xff;
                  }
                  else {
                    local_2c = (byte)uVar5;
                    local_39 = local_2c;
                  }
                  local_14[0] = local_39;
                  if ((uVar7 & 0xffff) == 0xffff) {
                    local_3a = 0xff;
                  }
                  else {
                    local_28 = (undefined1)uVar7;
                    local_3a = local_28;
                  }
                  local_14[1] = local_3a;
                  if ((uVar8 & 0xffff) == 0xffff) {
                    local_3b = 0xff;
                  }
                  else {
                    local_30 = (undefined1)uVar8;
                    local_3b = local_30;
                  }
                  local_14[2] = local_3b;
                  if ((uVar6 & 0xffff) == 0xffff) {
                    local_40 = 0;
                  }
                  else {
                    local_40 = (byte)uVar6;
                  }
                  local_1c[0] = local_40;
                  if ((local_8 & 0xffff) == 0xffff) {
                    local_44 = 0;
                  }
                  else {
                    local_44 = (undefined1)local_8;
                  }
                  local_1c[1] = local_44;
                  if ((local_c & 0xffff) == 0xffff) {
                    local_48 = 0;
                  }
                  else {
                    local_48 = (undefined1)local_c;
                  }
                  local_1c[2] = local_48;
                  FUN_0044b5a8(iVar10,(int)local_14,(uint)((local_18 & 0xffff) != 0));
                  FUN_0040dbed(&DAT_004b0770,iVar10);
                  bVar1 = FUN_004065d0(0x4a1b68);
                  for (local_24 = 0; local_24 < 3; local_24 = local_24 + 1) {
                    if (local_14[local_24] != 0xff) {
                      bVar2 = FUN_0040c74c((uint)(&DAT_004a1140 + (uint)local_14[local_24] * 0x19));
                      if ((CONCAT31(extraout_var,bVar2) != 0) && (local_1c[local_24] == 0)) {
                        iVar10 = FUN_0040c76e((uint)(&DAT_004a1140 + (uint)local_14[local_24] * 0x19
                                                    ));
                        if (iVar10 == 0) {
                          if (bVar1 < 0x24) {
                            local_1c[local_24] = (char)((uint)bVar1 % 0xc >> 2) + 1;
                          }
                          else {
                            local_1c[local_24] = 3;
                          }
                        }
                        else {
                          if (((int)(uint)bVar1 >> 2) + 1U < 10) {
                            local_4c = (char)((int)(uint)bVar1 >> 2) + 1;
                          }
                          else {
                            local_4c = 9;
                          }
                          local_1c[local_24] = local_4c;
                        }
                      }
                      FUN_0045991b(&DAT_004b5df0,(uint)local_14[local_24],local_1c[local_24],0,
                                   0xffff,0);
                      uVar3 = FUN_00409600((int)(&DAT_004a1140 + (uint)local_14[local_24] * 0x19));
                      if (CONCAT31(extraout_var_00,uVar3) != 0) {
                        FUN_0041a1b0(local_14[local_24] + 3,1);
                      }
                    }
                  }
                  uVar4 = 1;
                }
              }
            }
          }
        }
      }
    }
  }
  return uVar4;
}

