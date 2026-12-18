/* Ghidra pseudocode, not original source. Address: 00411c36 */

undefined4 __cdecl FUN_00411c36(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined3 extraout_var;
  uint uVar8;
  int iVar9;
  undefined1 local_18;
  undefined1 local_14;
  undefined1 local_10;
  undefined1 local_c;
  
  uVar2 = FUN_004183f7(param_1,2);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,4);
    if (uVar4 == 0x80000000) {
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
            bVar1 = FUN_0040b922();
            uVar8 = CONCAT31(extraout_var,bVar1);
            if (uVar8 == 0) {
              uVar3 = 0;
            }
            else if (((uVar2 & 0xffff) < 0x201) ||
                    ((uVar8 = uVar2 & 0xffff, 0x3ff < uVar8 && ((uVar2 & 0xffff) < 0x403)))) {
              local_10 = (undefined1)uVar7;
              local_c = (undefined1)uVar6;
              local_18 = (undefined1)uVar5;
              local_14 = (undefined1)uVar4;
              iVar9 = FUN_0045b4a5(uVar2 & 0xffff,local_14,local_18,
                                   CONCAT31((int3)(uVar8 >> 8),local_c),
                                   CONCAT31((int3)((uVar2 & 0xffff) >> 8),local_10));
              if (iVar9 == 0) {
                uVar3 = 0;
              }
              else {
                uVar3 = 1;
              }
            }
            else {
              uVar3 = 0;
            }
          }
        }
      }
    }
  }
  return uVar3;
}

