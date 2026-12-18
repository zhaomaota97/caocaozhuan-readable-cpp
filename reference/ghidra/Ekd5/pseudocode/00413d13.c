/* Ghidra pseudocode, not original source. Address: 00413d13 */

undefined4 __cdecl FUN_00413d13(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined1 local_18;
  undefined1 local_14;
  undefined1 local_10;
  undefined1 local_c;
  undefined1 local_8;
  
  uVar1 = FUN_004183f7(param_1,0x2d);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0xc);
    local_14 = (undefined1)uVar3;
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,0x1a);
      local_c = (undefined1)uVar4;
      if ((uVar4 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else {
        uVar5 = FUN_004183f7(param_1,0x1c);
        local_10 = (undefined1)uVar5;
        if ((uVar5 & 0xffff) == 0x8000) {
          uVar2 = 5;
        }
        else {
          uVar6 = FUN_004183f7(param_1,0x15);
          if ((uVar6 & 0xffff) == 0x8000) {
            uVar2 = 5;
          }
          else {
            local_8 = (undefined1)uVar1;
            switch(uVar1 & 0xffff) {
            case 0:
              if ((uVar3 & 0xffff) == 0xffff) {
                local_14 = 0;
              }
              FUN_0040bbd0(local_8,local_14);
              break;
            case 1:
              if ((uVar4 & 0xffff) == 0xffff) {
                local_c = 0;
              }
              FUN_0040bbd0(local_8,local_c);
              break;
            case 2:
              if ((uVar5 & 0xffff) == 0xffff) {
                local_10 = 0;
              }
              FUN_0040bbd0(local_8,local_10);
              break;
            case 3:
              local_18 = (undefined1)uVar6;
              FUN_0040bbd0(local_8,local_18);
              DAT_004b3d08 = local_18;
            }
            DAT_004abf9c = DAT_004abf9c | 2;
            uVar2 = 2;
          }
        }
      }
    }
  }
  return uVar2;
}

