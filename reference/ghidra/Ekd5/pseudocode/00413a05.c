/* Ghidra pseudocode, not original source. Address: 00413a05 */

undefined4 __cdecl FUN_00413a05(void *param_1)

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
    FUN_0042f699(2);
    uVar1 = 1;
  }
  return uVar1;
}

