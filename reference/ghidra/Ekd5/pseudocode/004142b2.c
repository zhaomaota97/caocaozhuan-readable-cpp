/* Ghidra pseudocode, not original source. Address: 004142b2 */

undefined4 __cdecl FUN_004142b2(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar1 = FUN_004183f7(param_1,4);
  if (uVar1 == 0x80000000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0x27);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      FUN_004184d1(param_1,uVar1,(uint)((uVar3 & 0xffff) != 0));
      uVar2 = 1;
    }
  }
  return uVar2;
}

