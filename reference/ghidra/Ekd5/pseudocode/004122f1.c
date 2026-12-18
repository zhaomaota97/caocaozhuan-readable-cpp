/* Ghidra pseudocode, not original source. Address: 004122f1 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_004122f1(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined2 local_30;
  undefined2 local_2e;
  undefined1 local_28;
  undefined1 local_20;
  uint local_18;
  undefined1 local_8;
  
  uVar1 = FUN_004183f7(param_1,0x26);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0x26);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,4);
      if (uVar4 == 0x80000000) {
        uVar2 = 5;
      }
      else {
        uVar5 = FUN_004183f7(param_1,0x3e);
        local_18 = uVar5 & 0xffff;
        if ((uVar5 & 0xffff) == 0x8000) {
          uVar2 = 5;
        }
        else {
          uVar6 = FUN_004183f7(param_1,0x32);
          if ((uVar6 & 0xffff) == 0x8000) {
            uVar2 = 5;
          }
          else {
            uVar6 = FUN_004183f7(param_1,2);
            local_2e = (undefined2)uVar6;
            if ((uVar6 & 0xffff) == 0x8000) {
              uVar2 = 5;
            }
            else {
              uVar7 = FUN_004183f7(param_1,0x32);
              if ((uVar7 & 0xffff) == 0x8000) {
                uVar2 = 5;
              }
              else {
                uVar7 = FUN_004183f7(param_1,2);
                local_30 = (undefined2)uVar7;
                if ((uVar7 & 0xffff) == 0x8000) {
                  uVar2 = 5;
                }
                else {
                  uVar8 = FUN_004183f7(param_1,0x47);
                  local_28 = (undefined1)uVar8;
                  if ((uVar8 & 0xffff) == 0x8000) {
                    uVar2 = 5;
                  }
                  else {
                    uVar9 = FUN_004183f7(param_1,0x22);
                    local_8 = (undefined1)uVar9;
                    if ((uVar9 & 0xffff) == 0x8000) {
                      uVar2 = 5;
                    }
                    else {
                      _DAT_00494fd0 = (ushort)((uVar1 & 0xffff) != 0);
                      local_20 = (undefined1)uVar3;
                      DAT_00496c9f = local_20;
                      FUN_00418df0(&DAT_00492f90,(char)uVar4);
                      if ((uVar5 & 0xffff) == 0xffff) {
                        local_18 = 0;
                      }
                      if (local_18 < 0x33) {
                        DAT_00496e23 = (char)local_18;
                      }
                      else {
                        local_18._0_1_ = -((char)local_18 + -0x32);
                        DAT_00496e23 = (char)local_18;
                      }
                      _DAT_00496c94 = (ushort)((uVar6 & 0xffff) != 0xffff);
                      if ((uVar6 & 0xffff) == 0xffff) {
                        local_2e = 0xffff;
                      }
                      _DAT_00496c96 = local_2e;
                      _DAT_00496c98 = (ushort)((uVar7 & 0xffff) != 0xffff);
                      if ((uVar7 & 0xffff) == 0xffff) {
                        local_30 = 0xffff;
                      }
                      _DAT_00496c9a = local_30;
                      if ((uVar8 & 0xffff) == 0xffff) {
                        local_28 = 0;
                      }
                      if ((uVar9 & 0xffff) == 0xffff) {
                        local_8 = 1;
                      }
                      DAT_00496e21 = local_28;
                      DAT_00496e22 = local_8;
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
  return uVar2;
}

