/* Ghidra pseudocode, not original source. Address: 004178c6 */

undefined4 __cdecl FUN_004178c6(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  char local_10;
  
  uVar1 = FUN_004183f7(param_1,0x26);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0x4e);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,0x26);
      if ((uVar4 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else {
        local_10 = (char)uVar3;
        FUN_0044847b(&DAT_004b3c80,uVar1 & 0xffff,local_10,uVar4 & 0xffff);
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}

