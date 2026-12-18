/* Ghidra pseudocode, not original source. Address: 0041431e */

undefined4 __cdecl FUN_0041431e(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_004183f7(param_1,0x2e);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    FUN_0042c858((short)uVar1);
    uVar2 = 1;
  }
  return uVar2;
}

