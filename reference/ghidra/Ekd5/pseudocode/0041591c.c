/* Ghidra pseudocode, not original source. Address: 0041591c */

undefined4 __cdecl FUN_0041591c(void *param_1)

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
  undefined3 extraout_var;
  uint *puVar10;
  uint local_20;
  byte local_1c;
  byte local_18;
  uint local_14;
  undefined1 local_10;
  
  uVar3 = FUN_004183f7(param_1,0x40);
  local_14 = uVar3 & 0xffff;
  if ((uVar3 & 0xffff) == 0x8000) {
    uVar4 = 5;
  }
  else {
    uVar5 = FUN_004183f7(param_1,2);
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
            uVar9 = FUN_004183f7(param_1,0x2b);
            local_10 = (undefined1)uVar9;
            if ((uVar9 & 0xffff) == 0x8000) {
              uVar4 = 5;
            }
            else {
              if ((uVar3 & 0xffff) == 0xffff) {
                local_14 = 0;
              }
              if ((uVar9 & 0xffff) == 0xffff) {
                local_10 = 2;
              }
              bVar1 = FUN_0040b922();
              if (CONCAT31(extraout_var,bVar1) != 0) {
                local_20 = 0xffff;
                if ((local_14 == 1) && (uVar6 < 0xf)) {
                  cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + uVar6 * 0x24));
                  if (cVar2 == '\x03') {
                    puVar10 = (uint *)FUN_00418dd0(&DAT_00492f90,uVar6);
                    local_20 = *puVar10;
                  }
                }
                else if (local_14 == 0) {
                  local_20 = uVar5 & 0xffff;
                }
                if (local_20 != 0xffff) {
                  local_1c = (byte)uVar8;
                  local_18 = (byte)uVar7;
                  FUN_004591a1(local_20,local_18,local_1c,local_10);
                  return 1;
                }
              }
              uVar4 = 1;
            }
          }
        }
      }
    }
  }
  return uVar4;
}

