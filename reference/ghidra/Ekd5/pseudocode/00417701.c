/* Ghidra pseudocode, not original source. Address: 00417701 */

undefined4 __cdecl FUN_00417701(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  ushort local_410 [512];
  uint local_10;
  byte *local_c;
  uint local_8;
  
  uVar1 = FUN_004183f7(param_1,0x26);
  local_8 = CONCAT22(local_8._2_2_,(short)uVar1);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    local_c = (byte *)FUN_004183f7(param_1,5);
    if (local_c == (byte *)0x80000000) {
      uVar2 = 5;
    }
    else {
      uVar1 = FUN_004183f7(param_1,0x26);
      local_10 = CONCAT22(local_10._2_2_,(short)uVar1);
      if ((uVar1 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else {
        FUN_004179a5((byte *)local_410,local_c);
        FUN_004431af(&DAT_004b3c80,local_8 & 0xffff,local_410,local_10 & 0xffff);
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}

