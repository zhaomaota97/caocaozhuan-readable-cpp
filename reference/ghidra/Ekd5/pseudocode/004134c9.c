/* Ghidra pseudocode, not original source. Address: 004134c9 */

undefined4 __cdecl FUN_004134c9(void *param_1)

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
    uVar3 = FUN_004183f7(param_1,0xd);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,0x2b);
      if ((uVar4 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else {
        FUN_00428b87((ushort)uVar1 | 0x1000,(short)uVar3,(short)uVar4);
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}

