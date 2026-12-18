/* Ghidra pseudocode, not original source. Address: 0040fa39 */

void __cdecl FUN_0040fa39(void *param_1,uint param_2,byte *param_3)

{
  uint uVar1;
  undefined4 local_10;
  
  uVar1 = FUN_0047fc5a((char *)param_3);
  if (uVar1 < param_2) {
    local_10 = param_2 - uVar1 >> 1;
  }
  else {
    local_10 = 0;
  }
  FUN_0040eb54(param_1,*(int *)((int)param_1 + 4) + local_10);
  FUN_0041e5db();
  FUN_0040f9cf(param_1,param_3);
  FUN_0041e5f6();
  return;
}

