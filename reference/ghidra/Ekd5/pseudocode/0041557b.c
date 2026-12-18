/* Ghidra pseudocode, not original source. Address: 0041557b */

undefined4 __cdecl FUN_0041557b(void *param_1)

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
  undefined3 extraout_var;
  undefined1 local_24;
  undefined1 local_20;
  undefined1 local_1c;
  undefined1 local_14;
  undefined1 local_10;
  uint local_c;
  uint local_8;
  
  uVar2 = FUN_004183f7(param_1,0x2c);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,2);
    local_c = uVar4 & 0xffff;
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
              local_20 = (undefined1)uVar9;
              if ((uVar9 & 0xffff) == 0x8000) {
                uVar3 = 5;
              }
              else {
                uVar10 = FUN_004183f7(param_1,0x26);
                local_8 = uVar10 & 0xffff;
                if ((uVar10 & 0xffff) == 0x8000) {
                  uVar3 = 5;
                }
                else {
                  if ((uVar10 & 0xffff) == 0xffff) {
                    local_8 = 0;
                  }
                  bVar1 = FUN_0040b922();
                  if (CONCAT31(extraout_var,bVar1) == 0) {
                    uVar3 = 1;
                  }
                  else {
                    if ((uVar2 & 0xffff) == 0) {
                      if ((0x3ff < (uVar4 & 0xffff)) && ((uVar4 & 0xffff) < 0x403)) {
                        local_c = FUN_0045602b((int *)&DAT_004b5df0);
                        local_c = local_c & 0xffff;
                      }
                      FUN_0045a7b7(local_c,0,local_8);
                    }
                    else {
                      if ((uVar9 & 0xffff) == 0xffff) {
                        local_20 = 6;
                      }
                      local_14 = (undefined1)uVar8;
                      local_10 = (undefined1)uVar7;
                      local_24 = (undefined1)uVar6;
                      local_1c = (undefined1)uVar5;
                      FUN_0045a80f(local_1c,local_24,CONCAT31((int3)(local_8 >> 8),local_10),
                                   CONCAT31((int3)((uVar9 & 0xffff) >> 8),local_14),
                                   CONCAT31(extraout_var,local_20),local_8,0);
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
  return uVar3;
}

