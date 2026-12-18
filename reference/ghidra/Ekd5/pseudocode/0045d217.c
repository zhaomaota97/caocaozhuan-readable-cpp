/* Ghidra pseudocode, not original source. Address: 0045d217 */

void __fastcall FUN_0045d217(void *param_1)

{
  undefined4 local_8;
  
  FUN_0041e5db();
  for (local_8 = 0; local_8 < *(uint *)((int)param_1 + 4); local_8 = local_8 + 1) {
    FUN_0045ce6d(param_1,local_8);
  }
  FUN_0047cae3(7);
  FUN_0041e5f6();
  FUN_0047cae3(0);
  FUN_0045daa5((int)param_1);
  return;
}

