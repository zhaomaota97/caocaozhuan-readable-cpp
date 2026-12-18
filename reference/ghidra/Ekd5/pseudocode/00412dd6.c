/* Ghidra pseudocode, not original source. Address: 00412dd6 */

undefined4 __cdecl FUN_00412dd6(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  byte bVar9;
  uint local_24;
  undefined1 local_20;
  uint local_10;
  uint local_c;
  undefined1 local_8;
  
  uVar1 = FUN_004183f7(param_1,2);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0x3b);
    local_c = uVar3 & 0xffff;
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,0x49);
      local_8 = (undefined1)uVar4;
      if ((uVar4 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else {
        uVar5 = FUN_004183f7(param_1,0x3c);
        local_10 = uVar5 & 0xffff;
        if ((uVar5 & 0xffff) == 0x8000) {
          uVar2 = 5;
        }
        else {
          uVar6 = FUN_004183f7(param_1,0x49);
          local_20 = (undefined1)uVar6;
          if ((uVar6 & 0xffff) == 0x8000) {
            uVar2 = 5;
          }
          else {
            uVar7 = FUN_004183f7(param_1,0x3d);
            local_24 = uVar7 & 0xffff;
            if ((uVar7 & 0xffff) == 0x8000) {
              uVar2 = 5;
            }
            else if (((uVar1 & 0xffff) == 0xffff) || (0x1ff < (uVar1 & 0xffff))) {
              uVar2 = 0;
            }
            else {
              if ((uVar3 & 0xffff) == 0xffff) {
                local_c = 0;
              }
              if ((uVar5 & 0xffff) == 0xffff) {
                local_10 = 0;
              }
              if ((uVar7 & 0xffff) == 0xffff) {
                local_24 = 0;
              }
              if ((uVar4 & 0xffff) == 0xffff) {
                local_8 = 0;
              }
              if ((uVar6 & 0xffff) == 0xffff) {
                local_20 = 0;
              }
              bVar9 = 0xf;
              while ((bVar9 < 0x73 &&
                     (*(uint *)(&DAT_00494fd4 + (uint)bVar9 * 0x40) != (uVar1 & 0xffff)))) {
                bVar9 = bVar9 + 1;
              }
              if (bVar9 < 0x73) {
                iVar8 = FUN_00418dd0(&DAT_00492f90,(uint)bVar9);
                *(uint *)(iVar8 + 0x14) = local_c & 0xff;
                *(uint *)(iVar8 + 0x18) = local_10 & 0xff;
                *(uint *)(iVar8 + 0x1c) = local_24 & 0xff;
                *(undefined1 *)(iVar8 + 0x20) = local_8;
                *(undefined1 *)(iVar8 + 0x21) = local_20;
                uVar2 = 1;
              }
              else {
                uVar2 = 0;
              }
            }
          }
        }
      }
    }
  }
  return uVar2;
}

