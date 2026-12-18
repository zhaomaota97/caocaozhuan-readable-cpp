/* Ghidra pseudocode, not original source. Address: 004158af */

undefined4 __cdecl FUN_004158af(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  undefined1 local_8;
  
  uVar1 = FUN_004183f7(param_1,0x12);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    local_8 = (byte)uVar1;
    if ((uVar1 & 0xffff) < 3) {
      FUN_0041a1b0(CONCAT31((int3)((uint)extraout_EDX >> 8),local_8),1);
    }
    FUN_0042b7c6(local_8);
    uVar2 = 1;
  }
  return uVar2;
}

