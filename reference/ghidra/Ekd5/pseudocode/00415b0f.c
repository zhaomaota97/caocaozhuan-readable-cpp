/* Ghidra pseudocode, not original source. Address: 00415b0f */

undefined4 __cdecl FUN_00415b0f(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_004183f7(param_1,4);
  if (uVar1 == 0x80000000) {
    uVar2 = 5;
  }
  else {
    FUN_0042c522(uVar1);
    uVar2 = 1;
  }
  return uVar2;
}

