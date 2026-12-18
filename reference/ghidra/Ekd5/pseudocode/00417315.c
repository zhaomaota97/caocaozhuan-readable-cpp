/* Ghidra pseudocode, not original source. Address: 00417315 */

undefined4 __cdecl FUN_00417315(void *param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined2 local_420;
  undefined2 local_41c;
  undefined2 local_418;
  ushort local_414 [512];
  uint local_14;
  byte *local_10;
  uint local_c;
  uint local_8;
  
  local_10 = (byte *)FUN_004183f7(param_1,5);
  if (local_10 == (byte *)0x80000000) {
    uVar1 = 5;
  }
  else {
    uVar2 = FUN_004183f7(param_1,0x26);
    local_c = CONCAT22(local_c._2_2_,(short)uVar2);
    if ((uVar2 & 0xffff) == 0x8000) {
      uVar1 = 5;
    }
    else {
      uVar2 = FUN_004183f7(param_1,0x26);
      local_8 = CONCAT22(local_8._2_2_,(short)uVar2);
      if ((uVar2 & 0xffff) == 0x8000) {
        uVar1 = 5;
      }
      else {
        uVar2 = FUN_004183f7(param_1,0x26);
        if ((uVar2 & 0xffff) == 0x8000) {
          uVar1 = 5;
        }
        else {
          if ((local_c & 0xffff) == 0xffff) {
            local_418 = 0;
          }
          else {
            local_418 = (undefined2)local_c;
          }
          local_c = CONCAT22(local_c._2_2_,local_418);
          if ((local_8 & 0xffff) == 0xffff) {
            local_41c = 0;
          }
          else {
            local_41c = (undefined2)local_8;
          }
          local_8 = CONCAT22(local_8._2_2_,local_41c);
          if ((uVar2 & 0xffff) == 0xffff) {
            local_420 = 0;
          }
          else {
            local_420 = (undefined2)uVar2;
          }
          local_14 = CONCAT22(local_14._2_2_,local_420);
          FUN_004179a5((byte *)local_414,local_10);
          FUN_004327ef(&DAT_004b2b98,local_414,local_c & 0xffff,local_8 & 0xffff,local_14 & 0xffff);
          uVar1 = 1;
        }
      }
    }
  }
  return uVar1;
}

