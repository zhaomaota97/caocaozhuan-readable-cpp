/* Ghidra pseudocode, not original source. Address: 0041311c */

undefined4 __cdecl FUN_0041311c(void *param_1)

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
  undefined3 extraout_var;
  undefined1 local_20;
  undefined1 local_1c;
  undefined1 local_18;
  undefined1 local_10;
  undefined1 local_c;
  uint local_8;
  
  uVar2 = FUN_004183f7(param_1,0x2c);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,2);
    local_8 = uVar4 & 0xffff;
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
              local_1c = (undefined1)uVar9;
              if ((uVar9 & 0xffff) == 0x8000) {
                uVar3 = 5;
              }
              else {
                bVar1 = FUN_0040b922();
                if (CONCAT31(extraout_var,bVar1) == 0) {
                  FUN_00428b22((ushort)uVar4 | 0x1000);
                }
                else if ((uVar2 & 0xffff) == 0) {
                  if ((0x3ff < (uVar4 & 0xffff)) && ((uVar4 & 0xffff) < 0x403)) {
                    local_8 = FUN_0045602b((int *)&DAT_004b5df0);
                    local_8 = local_8 & 0xffff;
                  }
                  FUN_0045a7b7(local_8,1,0);
                }
                else {
                  if ((uVar9 & 0xffff) == 0xffff) {
                    local_1c = 6;
                  }
                  local_10 = (undefined1)uVar8;
                  local_c = (undefined1)uVar7;
                  local_20 = (undefined1)uVar6;
                  local_18 = (undefined1)uVar5;
                  FUN_0045a80f(local_18,local_20,CONCAT31((int3)((uVar9 & 0xffff) >> 8),local_c),
                               CONCAT31((int3)((uVar2 & 0xffff) >> 8),local_10),
                               CONCAT31(extraout_var,local_1c),1,0);
                }
                uVar3 = 1;
              }
            }
          }
        }
      }
    }
  }
  return uVar3;
}

