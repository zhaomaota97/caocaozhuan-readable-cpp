/* Ghidra pseudocode, not original source. Address: 00414257 */

undefined4 __cdecl FUN_00414257(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  byte local_c;
  byte local_8;
  
  uVar1 = FUN_004183f7(param_1,4);
  if (uVar1 == 0x80000000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,4);
    if (uVar3 == 0x80000000) {
      uVar2 = 5;
    }
    else {
      local_c = (byte)uVar3;
      local_8 = (byte)uVar1;
      FUN_0045503f(&DAT_004b4250,local_8,local_c);
      uVar2 = 1;
    }
  }
  return uVar2;
}

