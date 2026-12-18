/* Ghidra pseudocode, not original source. Address: 0045f8ce */

undefined4 __cdecl FUN_0045f8ce(HINSTANCE param_1)

{
  ATOM AVar1;
  undefined2 extraout_var;
  undefined4 uVar2;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  undefined2 extraout_var_05;
  undefined2 extraout_var_06;
  undefined2 extraout_var_07;
  undefined2 extraout_var_08;
  undefined2 extraout_var_09;
  undefined2 extraout_var_10;
  undefined2 extraout_var_11;
  undefined2 extraout_var_12;
  undefined2 extraout_var_13;
  undefined2 extraout_var_14;
  undefined2 extraout_var_15;
  HWND pHVar3;
  tagPOINT local_14;
  int local_c;
  int local_8;
  
  AVar1 = FUN_0045fbbe(param_1);
  if (CONCAT22(extraout_var,AVar1) == 0) {
    uVar2 = 0;
  }
  else {
    AVar1 = FUN_0045fc27(param_1);
    if (CONCAT22(extraout_var_00,AVar1) == 0) {
      uVar2 = 0;
    }
    else {
      AVar1 = FUN_0045fc90(param_1);
      if (CONCAT22(extraout_var_01,AVar1) == 0) {
        uVar2 = 0;
      }
      else {
        AVar1 = FUN_0045fd04(param_1);
        if (CONCAT22(extraout_var_02,AVar1) == 0) {
          uVar2 = 0;
        }
        else {
          AVar1 = FUN_0045fd6d(param_1);
          if (CONCAT22(extraout_var_03,AVar1) == 0) {
            uVar2 = 0;
          }
          else {
            AVar1 = FUN_0045fdd6(param_1);
            if (CONCAT22(extraout_var_04,AVar1) == 0) {
              uVar2 = 0;
            }
            else {
              AVar1 = FUN_0045fe3f(param_1);
              if (CONCAT22(extraout_var_05,AVar1) == 0) {
                uVar2 = 0;
              }
              else {
                AVar1 = FUN_0045ff11(param_1);
                if (CONCAT22(extraout_var_06,AVar1) == 0) {
                  uVar2 = 0;
                }
                else {
                  AVar1 = FUN_0045ff71(param_1);
                  if (CONCAT22(extraout_var_07,AVar1) == 0) {
                    uVar2 = 0;
                  }
                  else {
                    AVar1 = FUN_0045ffd1(param_1);
                    if (CONCAT22(extraout_var_08,AVar1) == 0) {
                      uVar2 = 0;
                    }
                    else {
                      AVar1 = FUN_0046003a(param_1);
                      if (CONCAT22(extraout_var_09,AVar1) == 0) {
                        uVar2 = 0;
                      }
                      else {
                        AVar1 = FUN_004600a3(param_1);
                        if (CONCAT22(extraout_var_10,AVar1) == 0) {
                          uVar2 = 0;
                        }
                        else {
                          AVar1 = FUN_00460103(param_1);
                          if (CONCAT22(extraout_var_11,AVar1) == 0) {
                            uVar2 = 0;
                          }
                          else {
                            AVar1 = FUN_00460163(param_1);
                            if (CONCAT22(extraout_var_12,AVar1) == 0) {
                              uVar2 = 0;
                            }
                            else {
                              AVar1 = FUN_0045fea8(param_1);
                              if (CONCAT22(extraout_var_13,AVar1) == 0) {
                                uVar2 = 0;
                              }
                              else {
                                AVar1 = FUN_004601c3(param_1);
                                if (CONCAT22(extraout_var_14,AVar1) == 0) {
                                  uVar2 = 0;
                                }
                                else {
                                  AVar1 = FUN_0046022c(param_1);
                                  if (CONCAT22(extraout_var_15,AVar1) == 0) {
                                    uVar2 = 0;
                                  }
                                  else {
                                    for (local_c = 0; local_c < 0x15; local_c = local_c + 1) {
                                      local_14.x = *(LONG *)(&DAT_004867f0 + local_c * 0x10);
                                      local_14.y = *(LONG *)(&DAT_004867f4 + local_c * 0x10);
                                      ClientToScreen(DAT_004b6a68,&local_14);
                                      local_8 = local_14.x + DAT_0048e858;
                                      if (local_c == 2) {
                                        pHVar3 = CreateWindowExA(0,PTR_s_SmallMap_0048e4d0,
                                                                 &DAT_0048e520,0x80c80000,
                                                                 -DAT_0048e858,
                                                                 local_14.y + DAT_0048e85c,
                                                                 -0x80000000,-0x80000000,
                                                                 DAT_004b6a68,(HMENU)0x0,param_1,
                                                                 (LPVOID)0x0);
                                        (&DAT_004b5fd0)[local_c] = pHVar3;
                                      }
                                      else {
                                        pHVar3 = CreateWindowExA(0,(&PTR_s_SoldierFace_0048e4c8)
                                                                   [local_c],(LPCSTR)0x0,0x54000000,
                                                                 -DAT_0048e858,
                                                                 local_14.y + DAT_0048e85c,
                                                                 -0x80000000,-0x80000000,
                                                                 DAT_004b6a68,(HMENU)0x0,param_1,
                                                                 (LPVOID)0x0);
                                        (&DAT_004b5fd0)[local_c] = pHVar3;
                                      }
                                      if ((&DAT_004b5fd0)[local_c] == 0) {
                                        FUN_0047cae3(0);
                                        return 0;
                                      }
                                      FUN_0047ca88((&DAT_004b5fd0)[local_c],
                                                   (&DAT_004867f8)[local_c * 4],
                                                   (&DAT_004867fc)[local_c * 4],0);
                                    }
                                    FUN_0047cae3(0);
                                    uVar2 = 1;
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
      }
    }
  }
  return uVar2;
}

