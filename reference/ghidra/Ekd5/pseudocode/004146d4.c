/* Ghidra pseudocode, not original source. Address: 004146d4 */

undefined4 __cdecl FUN_004146d4(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  undefined3 extraout_var;
  undefined4 extraout_ECX;
  undefined1 local_30;
  undefined1 local_2c;
  undefined1 local_28;
  undefined1 local_24;
  undefined1 local_20;
  undefined1 local_1c;
  undefined1 local_18;
  undefined1 local_14;
  undefined4 local_8;
  
  uVar2 = FUN_004183f7(param_1,0x2c);
  local_8 = uVar2 & 0xffff;
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,2);
    if ((uVar4 & 0xffff) == 0x8000) {
      uVar3 = 5;
    }
    else {
      uVar5 = FUN_004183f7(param_1,4);
      if (uVar5 == 0x80000000) {
        uVar3 = 5;
      }
      else {
        uVar6 = FUN_004183f7(param_1,4);
        if (uVar6 == 0x80000000) {
          uVar3 = 5;
        }
        else {
          uVar7 = FUN_004183f7(param_1,4);
          if (uVar7 == 0x80000000) {
            uVar3 = 5;
          }
          else {
            uVar8 = FUN_004183f7(param_1,4);
            if (uVar8 == 0x80000000) {
              uVar3 = 5;
            }
            else {
              uVar9 = FUN_004183f7(param_1,3);
              if ((uVar9 & 0xffff) == 0x8000) {
                uVar3 = 5;
              }
              else {
                uVar10 = FUN_004183f7(param_1,7);
                if ((uVar10 & 0xffff) == 0x8000) {
                  uVar3 = 5;
                }
                else {
                  uVar11 = FUN_004183f7(param_1,2);
                  if ((uVar11 & 0xffff) == 0x8000) {
                    uVar3 = 5;
                  }
                  else {
                    uVar12 = FUN_004183f7(param_1,4);
                    if (uVar12 == 0x80000000) {
                      uVar3 = 5;
                    }
                    else {
                      uVar13 = FUN_004183f7(param_1,4);
                      if (uVar13 == 0x80000000) {
                        uVar3 = 5;
                      }
                      else {
                        if ((uVar2 & 0xffff) == 0xffff) {
                          local_8 = 0;
                        }
                        bVar1 = FUN_0040b922();
                        if (CONCAT31(extraout_var,bVar1) == 0) {
                          uVar3 = 1;
                        }
                        else {
                          local_24 = (byte)uVar13;
                          local_20 = (byte)uVar12;
                          local_14 = (byte)uVar10;
                          if (local_8 == 0) {
                            FUN_00459d8b(uVar4 & 0xffff,local_14,uVar11 & 0xffff,local_20,local_24);
                          }
                          else {
                            local_2c = (undefined1)uVar9;
                            local_1c = (undefined1)uVar8;
                            local_18 = (undefined1)uVar7;
                            local_30 = (undefined1)uVar6;
                            local_28 = (undefined1)uVar5;
                            FUN_00459e79(local_28,local_30,CONCAT31((int3)(local_8 >> 8),local_18),
                                         CONCAT31((int3)((uVar11 & 0xffff) >> 8),local_1c),
                                         CONCAT31((int3)((uint)extraout_ECX >> 8),local_2c),local_14
                                         ,uVar11 & 0xffff,local_20,local_24);
                          }
                          uVar3 = 1;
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
  return uVar3;
}

