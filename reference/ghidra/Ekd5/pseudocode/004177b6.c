/* Ghidra pseudocode, not original source. Address: 004177b6 */

undefined4 __cdecl FUN_004177b6(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined1 local_8;
  
  uVar1 = FUN_004183f7(param_1,0x26);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0x4c);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      local_8 = (undefined1)uVar3;
      FUN_00448524(&DAT_004b3c80,uVar1 & 0xffff,local_8);
      uVar2 = 1;
    }
  }
  return uVar2;
}

