/* Ghidra pseudocode, not original source. Address: 004150e7 */

undefined4 __cdecl FUN_004150e7(void *param_1)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  undefined3 extraout_var;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  ulonglong uVar17;
  undefined1 local_38;
  undefined1 local_34;
  byte local_30;
  byte local_2c;
  byte local_28;
  undefined1 local_24;
  byte local_20;
  undefined1 local_18;
  undefined1 local_14;
  uint local_c;
  byte local_8;
  
  uVar3 = FUN_004183f7(param_1,0x41);
  if ((uVar3 & 0xffff) == 0x8000) {
    uVar4 = 5;
  }
  else {
    uVar5 = FUN_004183f7(param_1,2);
    local_c = uVar5 & 0xffff;
    if ((uVar5 & 0xffff) == 0x8000) {
      uVar4 = 5;
    }
    else {
      uVar6 = FUN_004183f7(param_1,4);
      if (uVar6 == 0x80000000) {
        uVar4 = 5;
      }
      else {
        uVar7 = FUN_004183f7(param_1,4);
        if (uVar7 == 0x80000000) {
          uVar4 = 5;
        }
        else {
          uVar8 = FUN_004183f7(param_1,4);
          if (uVar8 == 0x80000000) {
            uVar4 = 5;
          }
          else {
            uVar9 = FUN_004183f7(param_1,4);
            if (uVar9 == 0x80000000) {
              uVar4 = 5;
            }
            else {
              uVar10 = FUN_004183f7(param_1,4);
              if (uVar10 == 0x80000000) {
                uVar4 = 5;
              }
              else {
                uVar11 = FUN_004183f7(param_1,3);
                local_24 = (undefined1)uVar11;
                if ((uVar11 & 0xffff) == 0x8000) {
                  uVar4 = 5;
                }
                else {
                  uVar12 = FUN_004183f7(param_1,0x2f);
                  if ((uVar12 & 0xffff) == 0x8000) {
                    uVar4 = 5;
                  }
                  else {
                    uVar13 = FUN_004183f7(param_1,0x18);
                    if ((uVar13 & 0xffff) == 0x8000) {
                      uVar4 = 5;
                    }
                    else {
                      uVar14 = FUN_004183f7(param_1,0x30);
                      if ((uVar14 & 0xffff) == 0x8000) {
                        uVar4 = 5;
                      }
                      else {
                        uVar15 = FUN_004183f7(param_1,4);
                        if (uVar15 == 0x80000000) {
                          uVar4 = 5;
                        }
                        else {
                          uVar16 = FUN_004183f7(param_1,4);
                          if (uVar16 == 0x80000000) {
                            uVar4 = 5;
                          }
                          else {
                            bVar1 = FUN_0040b922();
                            if (CONCAT31(extraout_var,bVar1) == 0) {
                              uVar4 = 1;
                            }
                            else {
                              if ((((uVar3 & 0xffff) == 0) && (0x3ff < (uVar5 & 0xffff))) &&
                                 ((uVar5 & 0xffff) < 0x403)) {
                                local_c = FUN_0045602b((int *)&DAT_004b5df0);
                                local_c = local_c & 0xffff;
                              }
                              if ((uVar3 & 0xffff) == 1) {
                                cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + uVar6 * 0x24));
                                if (cVar2 != '\x02') {
                                  return 1;
                                }
                                local_c = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + uVar6 * 0x24))
                                ;
                                local_c = local_c & 0xffff;
                              }
                              uVar5 = uVar3 & 0xffff;
                              if ((uVar5 == 2) && ((uVar11 & 0xffff) == 0xffff)) {
                                local_24 = 6;
                              }
                              uVar6 = uVar12 & 0xffff;
                              local_18 = (undefined1)uVar10;
                              local_38 = (undefined1)uVar8;
                              local_34 = (undefined1)uVar7;
                              if (uVar6 != 0xffff) {
                                uVar13 = uVar13 & 0xffff;
                                if (uVar13 == 0) {
                                  local_30 = 0;
                                }
                                else if (uVar13 == 1) {
                                  local_30 = 3;
                                }
                                else if (uVar13 == 2) {
                                  local_30 = 6;
                                }
                                else {
                                  local_30 = 3;
                                }
                                local_20 = (byte)uVar12;
                                if ((uVar3 & 0xffff) == 2) {
                                  uVar6 = FUN_0045ade5(local_34,local_38,uVar9 & 0xff,
                                                       CONCAT31((int3)(uVar13 >> 8),local_18),
                                                       CONCAT31((int3)(uVar6 >> 8),local_24),
                                                       local_20,local_30);
                                  uVar5 = extraout_ECX_00;
                                }
                                else {
                                  FUN_0045aa5c(local_c,local_20,local_30,1);
                                  uVar6 = FUN_00479a01(local_c);
                                  uVar5 = extraout_ECX;
                                }
                              }
                              uVar17 = CONCAT44(uVar14,uVar6) & 0xffffffffffff;
                              local_14 = (undefined1)uVar9;
                              if ((uVar14 & 0xffff) != 0xffff) {
                                local_2c = (byte)uVar14;
                                if ((uVar3 & 0xffff) == 2) {
                                  uVar17 = FUN_0045ade5(local_34,local_38,
                                                        CONCAT31((int3)(uVar5 >> 8),local_14),
                                                        uVar10 & 0xff,
                                                        CONCAT31((int3)((uVar14 & 0xffff) >> 8),
                                                                 local_24),6,local_2c);
                                  uVar5 = extraout_ECX_02;
                                }
                                else {
                                  FUN_0045aa5c(local_c,6,local_2c,1);
                                  uVar17 = FUN_00479a01(local_c);
                                  uVar5 = extraout_ECX_01;
                                }
                              }
                              uVar4 = (undefined4)uVar17;
                              if (uVar15 != 0) {
                                local_8 = (byte)uVar15;
                                if ((uVar3 & 0xffff) == 2) {
                                  uVar4 = FUN_0045ade5(local_34,local_38,
                                                       CONCAT31((int3)(uVar17 >> 0x28),local_14),
                                                       uVar10 & 0xff,
                                                       CONCAT31((int3)(uVar17 >> 8),local_24),7,
                                                       local_8);
                                  uVar5 = extraout_ECX_04;
                                }
                                else {
                                  FUN_0045aa5c(local_c,7,local_8,1);
                                  uVar4 = FUN_00479a01(local_c);
                                  uVar5 = extraout_ECX_03;
                                }
                              }
                              if (uVar16 != 0) {
                                local_28 = (byte)uVar16;
                                if ((uVar3 & 0xffff) == 2) {
                                  FUN_0045ade5(local_34,local_38,
                                               CONCAT31((int3)((uint)uVar4 >> 8),local_14),
                                               uVar10 & 0xff,CONCAT31((int3)(uVar5 >> 8),local_24),8
                                               ,local_28);
                                }
                                else {
                                  FUN_0045aa5c(local_c,8,local_28,1);
                                  FUN_00479a01(local_c);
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
            }
          }
        }
      }
    }
  }
  return uVar4;
}

