/* Ghidra pseudocode, not original source. Address: 004121ed */

undefined4 __cdecl FUN_004121ed(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_004183f7(param_1,0x1b);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    FUN_0042f754(uVar1 & 0xffff);
    uVar2 = 1;
  }
  return uVar2;
}

