/* Ghidra pseudocode, not original source. Address: 00412006 */

undefined4 __cdecl FUN_00412006(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined3 extraout_var;
  undefined1 local_18;
  uint local_8;
  
  uVar2 = FUN_004183f7(param_1,2);
  local_8 = uVar2 & 0xffff;
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,0x23);
    if ((uVar4 & 0xffff) == 0x8000) {
      uVar3 = 5;
    }
    else {
      uVar5 = FUN_004183f7(param_1,0x34);
      if ((uVar5 & 0xffff) == 0x8000) {
        uVar3 = 5;
      }
      else {
        uVar6 = FUN_004183f7(param_1,4);
        if (uVar6 == 0x80000000) {
          uVar3 = 5;
        }
        else {
          bVar1 = FUN_0040b922();
          if (((CONCAT31(extraout_var,bVar1) != 0) && (0x3ff < (uVar2 & 0xffff))) &&
             ((uVar2 & 0xffff) < 0x403)) {
            local_8 = FUN_0045602b((int *)&DAT_004b5df0);
            local_8 = local_8 & 0xffff;
          }
          if ((local_8 == 0xffff) || (0x200 < local_8)) {
            uVar3 = 0;
          }
          else if ((uVar4 & 0xffff) < 7) {
            uVar5 = uVar5 & 0xffff;
            local_18 = (undefined1)uVar4;
            if (uVar5 == 0) {
              FUN_00406f54(&DAT_004a1b68 + local_8 * 0x48,local_18,uVar6);
            }
            else if (uVar5 == 1) {
              FUN_00406e17(&DAT_004a1b68 + local_8 * 0x48,local_18,uVar6);
            }
            else {
              if (uVar5 != 2) {
                return 0;
              }
              uVar2 = FUN_00406d87(&DAT_004a1b68 + local_8 * 0x48,local_18);
              uVar2 = FUN_0047fa9e(uVar2,uVar6);
              FUN_00406f54(&DAT_004a1b68 + local_8 * 0x48,local_18,uVar2);
            }
            FUN_00479a01(local_8);
            uVar3 = 1;
          }
          else {
            uVar3 = 0;
          }
        }
      }
    }
  }
  return uVar3;
}

