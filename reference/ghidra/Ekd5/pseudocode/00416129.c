/* Ghidra pseudocode, not original source. Address: 00416129 */

/* WARNING: Removing unreachable block (ram,0x004161d8) */

undefined4 __cdecl FUN_00416129(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  undefined4 local_14;
  undefined4 local_10;
  undefined1 local_8;
  
  uVar1 = FUN_004183f7(param_1,2);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0x46);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,0x26);
      local_10 = uVar4 & 0xffff;
      if ((uVar4 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else {
        uVar5 = FUN_004183f7(param_1,0x26);
        local_14 = uVar5 & 0xffff;
        if ((uVar5 & 0xffff) == 0x8000) {
          uVar2 = 5;
        }
        else if ((uVar3 & 0xffff) == 0xffff) {
          uVar2 = 1;
        }
        else {
          if ((uVar4 & 0xffff) == 0xffff) {
            local_10 = 1;
          }
          if ((uVar5 & 0xffff) == 0xffff) {
            local_14 = 1;
          }
          local_8 = (char)uVar3;
          FUN_0045778f(uVar1 & 0xffff,local_8,(uint)(local_10 == 1),(uint)(local_14 == 1));
          uVar2 = 1;
        }
      }
    }
  }
  return uVar2;
}

