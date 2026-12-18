/* Ghidra pseudocode, not original source. Address: 004166eb */

undefined4 __cdecl FUN_004166eb(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined1 local_20;
  undefined4 local_1c;
  undefined1 local_14;
  undefined1 local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  uVar1 = FUN_004183f7(param_1,0x42);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0x43);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,0x44);
      if ((uVar4 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else {
        uVar5 = FUN_004183f7(param_1,4);
        if (uVar5 == 0x80000000) {
          uVar2 = 5;
        }
        else {
          uVar6 = FUN_004183f7(param_1,4);
          if (uVar6 == 0x80000000) {
            uVar2 = 5;
          }
          else {
            uVar7 = FUN_004183f7(param_1,0x26);
            local_1c = uVar7 & 0xffff;
            if ((uVar7 & 0xffff) == 0x8000) {
              uVar2 = 5;
            }
            else {
              uVar8 = FUN_004183f7(param_1,0x26);
              local_8 = uVar8 & 0xffff;
              if ((uVar8 & 0xffff) == 0x8000) {
                uVar2 = 5;
              }
              else {
                if ((uVar7 & 0xffff) == 0xffff) {
                  local_1c = 0;
                }
                if ((uVar8 & 0xffff) == 0xffff) {
                  local_8 = 0;
                }
                local_c = (byte)uVar1;
                local_14 = (byte)uVar6;
                local_10 = (byte)uVar5;
                if ((uVar3 & 0xffff) == 0) {
                  local_20 = (char)uVar4;
                  FUN_00456140(local_10,local_14,local_20,local_c,local_1c,local_8);
                }
                else {
                  FUN_004567c1(local_10,local_14,local_c,local_1c);
                }
                uVar2 = 1;
              }
            }
          }
        }
      }
    }
  }
  return uVar2;
}

