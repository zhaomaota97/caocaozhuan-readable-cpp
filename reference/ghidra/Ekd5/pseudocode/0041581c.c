/* Ghidra pseudocode, not original source. Address: 0041581c */

undefined4 __cdecl FUN_0041581c(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_004183f7(param_1,9);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    if ((uVar1 & 0xffff) == 0xff) {
      FUN_00418d20(&DAT_004b0770,0xff);
      FUN_00474619(0x4b69b8);
    }
    else {
      FUN_004745fe(&DAT_004b69b8,(uVar1 & 0xffff) + 2);
    }
    uVar2 = 1;
  }
  return uVar2;
}

