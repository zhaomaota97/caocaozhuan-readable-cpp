/* Ghidra pseudocode, not original source. Address: 00413bd1 */

undefined4 __cdecl FUN_00413bd1(void *param_1)

{
  byte *pbVar1;
  undefined4 uVar2;
  
  pbVar1 = (byte *)FUN_004183f7(param_1,5);
  if (pbVar1 == (byte *)0x80000000) {
    uVar2 = 5;
  }
  else {
    FUN_004179a5(&DAT_00496ca0,pbVar1);
    uVar2 = 1;
  }
  return uVar2;
}

