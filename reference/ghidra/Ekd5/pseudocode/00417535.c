/* Ghidra pseudocode, not original source. Address: 00417535 */

undefined4 __cdecl FUN_00417535(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar1 = FUN_004183f7(param_1,2);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,2);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else if ((((uVar1 & 0xffff) < 0x200) && ((uVar3 & 0xffff) < 0x200)) &&
            ((uVar1 & 0xffff) != (uVar3 & 0xffff))) {
      FUN_0044999f(&DAT_004b3c80,uVar1 & 0xffff,uVar3 & 0xffff);
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}

