/* Ghidra pseudocode, not original source. Address: 00416319 */

undefined4 __cdecl FUN_00416319(void *param_1)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  uint uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined3 extraout_var;
  byte local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  byte local_8;
  
  uVar4 = FUN_004183f7(param_1,2);
  if ((uVar4 & 0xffff) == 0x8000) {
    uVar5 = 5;
  }
  else {
    uVar6 = FUN_004183f7(param_1,0x3b);
    local_10 = uVar6 & 0xffff;
    if ((uVar6 & 0xffff) == 0x8000) {
      uVar5 = 5;
    }
    else {
      uVar7 = FUN_004183f7(param_1,0x49);
      local_8 = (byte)uVar7;
      if ((uVar7 & 0xffff) == 0x8000) {
        uVar5 = 5;
      }
      else {
        uVar8 = FUN_004183f7(param_1,0x3c);
        local_18 = uVar8 & 0xffff;
        if ((uVar8 & 0xffff) == 0x8000) {
          uVar5 = 5;
        }
        else {
          uVar9 = FUN_004183f7(param_1,0x49);
          local_1c = (byte)uVar9;
          if ((uVar9 & 0xffff) == 0x8000) {
            uVar5 = 5;
          }
          else {
            uVar10 = FUN_004183f7(param_1,0x3d);
            local_14 = uVar10 & 0xffff;
            if ((uVar10 & 0xffff) == 0x8000) {
              uVar5 = 5;
            }
            else if (((uVar4 & 0xffff) == 0xffff) || (0x1ff < (uVar4 & 0xffff))) {
              uVar5 = 0;
            }
            else {
              if ((uVar6 & 0xffff) == 0xffff) {
                local_10 = 0;
              }
              if ((uVar8 & 0xffff) == 0xffff) {
                local_18 = 0;
              }
              if ((uVar10 & 0xffff) == 0xffff) {
                local_14 = 0;
              }
              if ((uVar7 & 0xffff) == 0xffff) {
                local_8 = 0;
              }
              if ((uVar9 & 0xffff) == 0xffff) {
                local_1c = 0;
              }
              bVar1 = FUN_0040b922();
              if (CONCAT31(extraout_var,bVar1) == 0) {
                if (local_10 != 0) {
                  if (local_10 == 1) {
                    FUN_00407dc4(&DAT_004a1b68 + (uVar4 & 0xffff) * 0x48,0);
                  }
                  else {
                    FUN_00407dec(&DAT_004a1b68 + (uVar4 & 0xffff) * 0x48,0,local_10,local_8);
                  }
                }
                if (local_18 != 0) {
                  if (local_10 == 1) {
                    FUN_00407dc4(&DAT_004a1b68 + (uVar4 & 0xffff) * 0x48,1);
                  }
                  else {
                    FUN_00407dec(&DAT_004a1b68 + (uVar4 & 0xffff) * 0x48,1,local_18,local_1c);
                  }
                }
                if (local_14 != 0) {
                  if (local_10 == 1) {
                    FUN_00407dc4(&DAT_004a1b68 + (uVar4 & 0xffff) * 0x48,2);
                  }
                  else {
                    FUN_00407dec(&DAT_004a1b68 + (uVar4 & 0xffff) * 0x48,2,local_14,0xff);
                  }
                }
              }
              else {
                bVar2 = 0;
                while ((bVar2 < 0x73 &&
                       ((cVar3 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24)),
                        cVar3 == '\0' ||
                        (uVar6 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24)),
                        uVar6 != (uVar4 & 0xffff)))))) {
                  if (bVar2 == 0x72) {
                    return 0;
                  }
                  bVar2 = bVar2 + 1;
                }
                if (local_10 != 0) {
                  FUN_004429f9(&DAT_004b2c50 + (uint)bVar2 * 0x24,0,local_10,local_8);
                }
                if (local_18 != 0) {
                  FUN_004429f9(&DAT_004b2c50 + (uint)bVar2 * 0x24,1,local_18,local_1c);
                }
                if (local_14 != 0) {
                  FUN_004429f9(&DAT_004b2c50 + (uint)bVar2 * 0x24,2,local_14,0xff);
                }
              }
              uVar5 = 1;
            }
          }
        }
      }
    }
  }
  return uVar5;
}

