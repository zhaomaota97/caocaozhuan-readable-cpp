/* Ghidra pseudocode, not original source. Address: 004157b4 */

undefined4 __cdecl FUN_004157b4(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar1 = FUN_004183f7(param_1,0x1e);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,4);
    if (uVar3 == 0x80000000) {
      uVar2 = 5;
    }
    else {
      FUN_00474a07(&DAT_004b69b0,uVar1 & 0xffff,uVar3);
      uVar2 = 1;
    }
  }
  return uVar2;
}

