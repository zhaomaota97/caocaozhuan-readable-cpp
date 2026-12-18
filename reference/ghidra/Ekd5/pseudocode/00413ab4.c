/* Ghidra pseudocode, not original source. Address: 00413ab4 */

undefined4 __cdecl FUN_00413ab4(void *param_1)

{
  undefined4 uVar1;
  byte local_408 [1024];
  byte *local_8;
  
  local_8 = (byte *)FUN_004183f7(param_1,5);
  if (local_8 == (byte *)0x80000000) {
    uVar1 = 5;
  }
  else {
    FUN_004179a5(local_408,local_8);
    FUN_0040bb78((char *)local_408);
    uVar1 = 1;
  }
  return uVar1;
}

