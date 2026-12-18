/* Ghidra pseudocode, not original source. Address: 004172bb */

undefined4 __cdecl FUN_004172bb(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_004183f7(param_1,2);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else if ((uVar1 & 0xffff) < 0x200) {
    FUN_00433070(&DAT_004b2b98,uVar1 & 0xffff);
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

