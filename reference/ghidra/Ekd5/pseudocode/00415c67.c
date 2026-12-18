/* Ghidra pseudocode, not original source. Address: 00415c67 */

undefined4 __cdecl FUN_00415c67(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_004183f7(param_1,0x37);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    FUN_00426bd5();
    FUN_00418d60(&DAT_004b0770,(char)uVar1);
    uVar2 = 9;
  }
  return uVar2;
}

