/* Ghidra pseudocode, not original source. Address: 004132d4 */

undefined4 __cdecl FUN_004132d4(void *param_1)

{
  bool bVar1;
  char cVar2;
  short sVar3;
  uint uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined3 extraout_var;
  uint *puVar11;
  uint local_20;
  undefined2 local_1c;
  undefined2 local_18;
  uint local_14;
  
  uVar4 = FUN_004183f7(param_1,0x40);
  local_14 = uVar4 & 0xffff;
  if ((uVar4 & 0xffff) == 0x8000) {
    uVar5 = 5;
  }
  else {
    uVar6 = FUN_004183f7(param_1,2);
    if ((uVar6 & 0xffff) == 0x8000) {
      uVar5 = 5;
    }
    else {
      uVar7 = FUN_004183f7(param_1,4);
      if (uVar7 == 0x80000000) {
        uVar5 = 5;
      }
      else {
        uVar8 = FUN_004183f7(param_1,4);
        if (uVar8 == 0x80000000) {
          uVar5 = 5;
        }
        else {
          uVar9 = FUN_004183f7(param_1,4);
          if (uVar9 == 0x80000000) {
            uVar5 = 5;
          }
          else {
            uVar10 = FUN_004183f7(param_1,0x2b);
            if ((uVar10 & 0xffff) == 0x8000) {
              uVar5 = 5;
            }
            else {
              if ((uVar4 & 0xffff) == 0xffff) {
                local_14 = 0;
              }
              bVar1 = FUN_0040b922();
              if (CONCAT31(extraout_var,bVar1) == 0) {
                local_1c = (undefined2)uVar9;
                local_18 = (undefined2)uVar8;
                FUN_00429159((ushort)uVar6 | 0x1000,local_18,local_1c,(ushort)uVar10);
                sVar3 = FUN_00418c00(&DAT_00492f90);
                if (sVar3 == 0x32) {
                  FUN_0042c858(0);
                  uVar5 = 1;
                }
                else {
                  uVar5 = 2;
                }
              }
              else {
                local_20 = 0xffff;
                if ((local_14 == 1) && (uVar7 < 0xf)) {
                  cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + uVar7 * 0x24));
                  if (cVar2 == '\x02') {
                    puVar11 = (uint *)FUN_00418dd0(&DAT_00492f90,uVar7);
                    local_20 = *puVar11;
                  }
                }
                else if (local_14 == 0) {
                  local_20 = uVar6 & 0xffff;
                }
                if (local_20 == 0xffff) {
                  uVar5 = 0;
                }
                else {
                  local_1c._0_1_ = (byte)uVar9;
                  local_18._0_1_ = (byte)uVar8;
                  FUN_00459487(local_20,(byte)local_18,(byte)local_1c,uVar10 & 0xffff);
                  uVar5 = 1;
                }
              }
            }
          }
        }
      }
    }
  }
  return uVar5;
}

