/* Ghidra pseudocode, not original source. Address: 00415e31 */

undefined4 __cdecl FUN_00415e31(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int *piVar7;
  undefined1 local_1c;
  undefined1 local_18;
  undefined1 local_14;
  uint local_8;
  
  uVar1 = FUN_004183f7(param_1,4);
  if (uVar1 == 0x80000000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,4);
    if (uVar3 == 0x80000000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,4);
      if (uVar4 == 0x80000000) {
        uVar2 = 5;
      }
      else {
        uVar5 = FUN_004183f7(param_1,0x2b);
        if ((uVar5 & 0xffff) == 0x8000) {
          uVar2 = 5;
        }
        else {
          uVar6 = FUN_004183f7(param_1,0x26);
          local_8 = uVar6 & 0xffff;
          if ((uVar6 & 0xffff) == 0x8000) {
            uVar2 = 5;
          }
          else {
            if ((uVar6 & 0xffff) == 0xffff) {
              local_8 = 0;
            }
            piVar7 = (int *)FUN_00418dd0(&DAT_00492f90,uVar1);
            if ((*piVar7 != 0xffff) && ((piVar7[2] & 3U) == 0)) {
              local_18 = (undefined1)uVar3;
              *(undefined1 *)(piVar7 + 1) = local_18;
              local_1c = (undefined1)uVar4;
              *(undefined1 *)((int)piVar7 + 5) = local_1c;
              local_14 = (undefined1)uVar5;
              uVar1 = FUN_00449b27(local_14);
              piVar7[2] = -(uint)(local_8 != 0) & 4 | uVar1;
            }
            uVar2 = 1;
          }
        }
      }
    }
  }
  return uVar2;
}

