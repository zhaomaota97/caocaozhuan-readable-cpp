/* Ghidra pseudocode, not original source. Address: 00415f65 */

/* WARNING: Removing unreachable block (ram,0x00416066) */

undefined4 __cdecl FUN_00415f65(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_c;
  
  uVar1 = FUN_004183f7(param_1,2);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,2);
    local_1c = uVar3 & 0xffff;
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,0x2b);
      if ((uVar4 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else {
        uVar5 = FUN_004183f7(param_1,0x26);
        local_14 = uVar5 & 0xffff;
        if ((uVar5 & 0xffff) == 0x8000) {
          uVar2 = 5;
        }
        else {
          uVar6 = FUN_004183f7(param_1,0x26);
          local_c = uVar6 & 0xffff;
          if ((uVar6 & 0xffff) == 0x8000) {
            uVar2 = 5;
          }
          else {
            uVar7 = FUN_004183f7(param_1,0x26);
            local_18 = uVar7 & 0xffff;
            if ((uVar7 & 0xffff) == 0x8000) {
              uVar2 = 5;
            }
            else {
              if ((uVar3 & 0xffff) == 0xffff) {
                local_1c = 0xffff;
              }
              if ((uVar5 & 0xffff) == 0xffff) {
                local_14 = 0;
              }
              if ((uVar6 & 0xffff) == 0xffff) {
                local_c = 1;
              }
              if ((uVar7 & 0xffff) == 0xffff) {
                local_18 = 1;
              }
              FUN_00457428(uVar1 & 0xffff,local_1c,(byte)uVar4,(uint)(local_14 == 1),
                           (uint)(local_c == 1),(uint)(local_18 == 1));
              uVar2 = 1;
            }
          }
        }
      }
    }
  }
  return uVar2;
}

