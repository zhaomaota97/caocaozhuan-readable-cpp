/* Ghidra pseudocode, not original source. Address: 00411fdc */

undefined4 __cdecl FUN_00411fdc(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_004183f7(param_1,5);
  if (uVar1 == 0x80000000) {
    uVar2 = 5;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

