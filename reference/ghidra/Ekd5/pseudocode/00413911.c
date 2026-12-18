/* Ghidra pseudocode, not original source. Address: 00413911 */

undefined4 __cdecl FUN_00413911(void *param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined3 extraout_var;
  ushort local_41c [514];
  undefined4 local_18;
  byte *local_14;
  byte *local_10;
  uint local_c;
  uint local_8;
  
  uVar2 = FUN_004183f7(param_1,2);
  local_8 = CONCAT22(local_8._2_2_,(short)uVar2);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar2 = FUN_004183f7(param_1,2);
    local_c = CONCAT22(local_c._2_2_,(short)uVar2);
    if ((uVar2 & 0xffff) == 0x8000) {
      uVar3 = 5;
    }
    else {
      local_14 = (byte *)FUN_004183f7(param_1,5);
      if (local_14 == (byte *)0x80000000) {
        uVar3 = 5;
      }
      else {
        local_18 = 0;
        local_10 = local_14;
        bVar1 = FUN_0040b922();
        if (CONCAT31(extraout_var,bVar1) == 0) {
          uVar3 = 1;
        }
        else if ((local_c & 0xffff) == 0xffff) {
          uVar3 = 1;
        }
        else {
          FUN_004179a5((byte *)local_41c,local_10);
          FUN_00459777(local_41c,local_8 & 0xffff,local_c & 0xffff);
          uVar3 = 1;
        }
      }
    }
  }
  return uVar3;
}

