/* Ghidra pseudocode, not original source. Address: 00414361 */

undefined4 __cdecl FUN_00414361(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_004183f7(param_1,0x36);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    FUN_00418518(param_1,uVar1 & 0xffff);
    uVar2 = 1;
  }
  return uVar2;
}

