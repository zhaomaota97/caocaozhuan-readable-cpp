/* Ghidra pseudocode, not original source. Address: 004171ff */

undefined4 __cdecl FUN_004171ff(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar1 = FUN_004183f7(param_1,2);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,4);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,4);
      if ((uVar4 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else if ((uVar1 & 0xffff) < 0x200) {
        FUN_00432af4(&DAT_004b2b98,uVar1 & 0xffff,(void *)(uVar3 & 0xffff),uVar4 & 0xffff);
        uVar2 = 1;
      }
      else {
        uVar2 = 0;
      }
    }
  }
  return uVar2;
}

