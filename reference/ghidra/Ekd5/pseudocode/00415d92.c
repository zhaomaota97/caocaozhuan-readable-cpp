/* Ghidra pseudocode, not original source. Address: 00415d92 */

undefined4 __cdecl FUN_00415d92(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint local_c;
  
  uVar1 = FUN_004183f7(param_1,4);
  if (uVar1 == 0x80000000) {
    uVar2 = 5;
  }
  else {
    for (local_c = 0; local_c < 5; local_c = local_c + 1) {
      uVar1 = FUN_004183f7(param_1,0x38);
      *(uint *)(&DAT_004b09f0 + local_c * 4) = uVar1;
    }
    for (local_c = 0; local_c < 5; local_c = local_c + 1) {
      uVar1 = FUN_004183f7(param_1,0x39);
      *(uint *)(&DAT_004b0a04 + local_c * 4) = uVar1;
    }
    FUN_0041856a();
    uVar2 = 1;
  }
  return uVar2;
}

