/* Ghidra pseudocode, not original source. Address: 00414f42 */

undefined4 __cdecl FUN_00414f42(void *param_1)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  undefined3 extraout_var;
  int iVar7;
  uint local_10;
  
  uVar3 = FUN_004183f7(param_1,0x40);
  local_10 = uVar3 & 0xffff;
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
        if ((uVar3 & 0xffff) == 0xffff) {
          local_10 = 0;
        }
        bVar1 = FUN_0040b922();
        if (CONCAT31(extraout_var,bVar1) == 0) {
          uVar4 = 0;
        }
        else {
          if (local_10 == 0) {
            FUN_004570ee(uVar5 & 0xffff);
          }
          else if ((local_10 == 1) && (uVar6 < 0xf)) {
            cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + uVar6 * 0x24));
            if (cVar2 == '\x01') {
              iVar7 = FUN_00418dd0(&DAT_00492f90,uVar6);
              FUN_00442b03(&DAT_004b2c50 + uVar6 * 0x24,*(byte *)(iVar7 + 4),
                           *(undefined1 *)(iVar7 + 5),*(uint *)(iVar7 + 8) & 8,0);
              FUN_0047467a(&DAT_004b69b0,0xf,1);
              FUN_0045503f(&DAT_004b4250,*(byte *)(iVar7 + 4),*(byte *)(iVar7 + 5));
              FUN_0043fcc9((int)(&DAT_004b2c50 + uVar6 * 0x24));
              FUN_0044a88a(0x4b3d08);
              FUN_00403340(&DAT_004b1b18,4);
              FUN_0042c4e0();
            }
          }
          uVar4 = 1;
        }
      }
    }
  }
  return uVar4;
}

