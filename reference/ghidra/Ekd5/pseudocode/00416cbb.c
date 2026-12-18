/* Ghidra pseudocode, not original source. Address: 00416cbb */

undefined4 __cdecl FUN_00416cbb(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined3 extraout_var;
  undefined1 local_18;
  undefined1 local_14;
  undefined1 local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  uVar2 = FUN_004183f7(param_1,4);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,4);
    if ((uVar4 & 0xffff) == 0x8000) {
      uVar3 = 5;
    }
    else {
      uVar5 = FUN_004183f7(param_1,4);
      if ((uVar5 & 0xffff) == 0x8000) {
        uVar3 = 5;
      }
      else {
        uVar6 = FUN_004183f7(param_1,4);
        if ((uVar6 & 0xffff) == 0x8000) {
          uVar3 = 5;
        }
        else {
          uVar7 = FUN_004183f7(param_1,0x26);
          local_8 = uVar7 & 0xffff;
          if ((uVar7 & 0xffff) == 0x8000) {
            uVar3 = 5;
          }
          else {
            if ((uVar7 & 0xffff) == 0xffff) {
              local_8 = 0;
            }
            bVar1 = FUN_0040b922();
            if (CONCAT31(extraout_var,bVar1) != 0) {
              local_10 = (undefined1)uVar2;
              DAT_004b3d14 = local_10;
              local_14 = (undefined1)uVar4;
              DAT_004b3d15 = local_14;
              local_18 = (undefined1)uVar5;
              DAT_004b3d16 = local_18;
              local_c = (undefined1)uVar6;
              DAT_004b3d17 = local_c;
              DAT_004b3d10 = (uint)(local_8 == 0);
              FUN_0045a0ce(local_8);
            }
            uVar3 = 1;
          }
        }
      }
    }
  }
  return uVar3;
}

