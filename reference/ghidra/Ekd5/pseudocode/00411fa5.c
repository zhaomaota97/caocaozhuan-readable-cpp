/* Ghidra pseudocode, not original source. Address: 00411fa5 */

undefined1 __cdecl FUN_00411fa5(void *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined1 uVar3;
  
  uVar1 = FUN_004183f7(param_1,4);
  if (uVar1 == 0x80000000) {
    uVar3 = 5;
  }
  else {
    uVar2 = FUN_00418504((int)param_1);
    uVar3 = uVar1 == uVar2;
  }
  return uVar3;
}

