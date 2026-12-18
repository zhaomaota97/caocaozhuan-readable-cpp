/* Ghidra pseudocode, not original source. Address: 00415b45 */

undefined4 __cdecl FUN_00415b45(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  byte bVar4;
  uint local_c;
  
  uVar1 = FUN_004183f7(param_1,0x2e);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    local_c = FUN_004183f7(param_1,4);
    if (local_c == 0x80000000) {
      uVar2 = 5;
    }
    else {
      for (bVar4 = 0; bVar4 < 5; bVar4 = bVar4 + 1) {
        uVar3 = FUN_004183f7(param_1,0x38);
        *(uint *)(&DAT_004b09f0 + (uint)bVar4 * 4) = uVar3;
      }
      for (bVar4 = 0; bVar4 < 5; bVar4 = bVar4 + 1) {
        uVar3 = FUN_004183f7(param_1,0x39);
        *(uint *)(&DAT_004b0a04 + (uint)bVar4 * 4) = uVar3;
      }
      if (local_c == 0) {
        local_c = 1;
      }
      DAT_004b09ec = (undefined1)local_c;
      if ((uVar1 & 0xffff) == 0) {
        FUN_00419fe2(0x496f38);
      }
      else {
        FUN_00419d22(&DAT_00496f38,0);
      }
      uVar2 = 1;
    }
  }
  return uVar2;
}

