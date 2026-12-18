/* Ghidra pseudocode, not original source. Address: 004034b0 */

void __fastcall FUN_004034b0(int param_1)

{
  undefined4 local_8;
  
  for (local_8 = 0; local_8 < 0x28; local_8 = local_8 + 1) {
    FUN_00481020(*(undefined **)(param_1 + local_8 * 4));
    FUN_00481020(*(undefined **)(param_1 + 0xa0 + local_8 * 4));
  }
  return;
}

