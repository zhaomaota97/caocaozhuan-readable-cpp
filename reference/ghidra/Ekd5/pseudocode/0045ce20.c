/* Ghidra pseudocode, not original source. Address: 0045ce20 */

void __fastcall FUN_0045ce20(void *param_1)

{
  undefined4 local_8;
  
  FUN_0041e5db();
  for (local_8 = 0; local_8 < *(uint *)((int)param_1 + 0x108); local_8 = local_8 + 1) {
    FUN_0045cd34(param_1,local_8);
  }
  FUN_0041e5f6();
  FUN_0045daa5((int)param_1);
  return;
}

