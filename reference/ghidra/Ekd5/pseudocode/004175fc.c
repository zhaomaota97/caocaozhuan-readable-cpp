/* Ghidra pseudocode, not original source. Address: 004175fc */

undefined4 __cdecl FUN_004175fc(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  ushort local_410 [512];
  byte *local_10;
  uint local_c;
  undefined2 local_8;
  undefined2 uStack_6;
  
  uVar1 = FUN_004183f7(param_1,0x26);
  local_c = CONCAT22(local_c._2_2_,(short)uVar1);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    local_10 = (byte *)FUN_004183f7(param_1,5);
    if (local_10 == (byte *)0x80000000) {
      uVar2 = 5;
    }
    else {
      uVar1 = FUN_004183f7(param_1,0x4c);
      _local_8 = CONCAT22(uStack_6,(short)uVar1);
      if ((uVar1 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else {
        FUN_004179a5((byte *)local_410,local_10);
        FUN_00449480(&DAT_004b3c80,local_c & 0xffff,local_410,(char)local_8);
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}

