/* Ghidra pseudocode, not original source. Address: 004176bc */

undefined4 __cdecl FUN_004176bc(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_004183f7(param_1,0x26);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    FUN_004490da(&DAT_004b3c80,uVar1 & 0xffff);
    uVar2 = 1;
  }
  return uVar2;
}

