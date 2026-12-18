/* Ghidra pseudocode, not original source. Address: 00413efb */

undefined4 __cdecl FUN_00413efb(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined3 extraout_var;
  undefined4 local_18;
  undefined1 local_14;
  undefined1 local_10;
  undefined4 local_c;
  
  uVar2 = FUN_004183f7(param_1,4);
  if (uVar2 == 0x80000000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,4);
    if (uVar4 == 0x80000000) {
      uVar3 = 5;
    }
    else {
      uVar5 = FUN_004183f7(param_1,0x10);
      if ((uVar5 & 0xffff) == 0x8000) {
        uVar3 = 5;
      }
      else {
        uVar6 = FUN_004183f7(param_1,0x26);
        local_18 = uVar6 & 0xffff;
        if ((uVar6 & 0xffff) == 0x8000) {
          uVar3 = 5;
        }
        else {
          uVar7 = FUN_004183f7(param_1,0x26);
          local_c = uVar7 & 0xffff;
          if ((uVar7 & 0xffff) == 0x8000) {
            uVar3 = 5;
          }
          else {
            if ((uVar6 & 0xffff) == 0xffff) {
              local_18 = 0;
            }
            if ((uVar7 & 0xffff) == 0xffff) {
              local_c = 0;
            }
            bVar1 = FUN_0040b922();
            if (CONCAT31(extraout_var,bVar1) != 0) {
              local_14 = (byte)uVar4;
              local_10 = (byte)uVar2;
              if ((uVar5 & 0xffff) == 0) {
                FUN_00456140(local_10,local_14,'\x1a',0,local_18,local_c);
              }
              else if ((uVar5 & 0xffff) == 1) {
                FUN_004567c1(local_10,local_14,0,local_18);
              }
            }
            uVar3 = 1;
          }
        }
      }
    }
  }
  return uVar3;
}

