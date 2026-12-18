/* Ghidra pseudocode, not original source. Address: 00413010 */

undefined4 __cdecl FUN_00413010(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined3 extraout_var;
  undefined2 local_18;
  undefined2 local_14;
  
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
        uVar6 = FUN_004183f7(param_1,0x2b);
        if ((uVar6 & 0xffff) == 0x8000) {
          uVar3 = 5;
        }
        else {
          uVar7 = FUN_004183f7(param_1,0xd);
          if ((uVar7 & 0xffff) == 0x8000) {
            uVar3 = 5;
          }
          else {
            bVar1 = FUN_0040b922();
            if (CONCAT31(extraout_var,bVar1) == 0) {
              local_18 = (ushort)uVar5;
              local_14 = (ushort)uVar4;
              FUN_0042909d((ushort)uVar2,local_14,local_18,0,(ushort)uVar6,(ushort)uVar7);
            }
            else {
              FUN_004570ee(uVar2 & 0xffff);
            }
            uVar3 = 1;
          }
        }
      }
    }
  }
  return uVar3;
}

