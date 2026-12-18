/* Ghidra pseudocode, not original source. Address: 00415cbf */

undefined4 __cdecl FUN_00415cbf(void *param_1)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar2 = FUN_004183f7(param_1,2);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar4 = FUN_004183f7(param_1,0xe);
    if ((uVar4 & 0xffff) == 0x8000) {
      uVar3 = 5;
    }
    else {
      uVar5 = FUN_004183f7(param_1,0x3a);
      if ((uVar5 & 0xffff) == 0x8000) {
        uVar3 = 5;
      }
      else {
        bVar1 = FUN_00418d80((int)(&DAT_004a1b68 + (uVar2 & 0xffff) * 0x48));
        if ((uint)bVar1 == (uVar4 & 0xffff)) {
          if ((uVar5 & 0xffff) == 0) {
            uVar3 = 0;
          }
          else {
            uVar3 = 1;
          }
        }
        else if ((uVar5 & 0xffff) == 0) {
          uVar3 = 1;
        }
        else {
          uVar3 = 0;
        }
      }
    }
  }
  return uVar3;
}

