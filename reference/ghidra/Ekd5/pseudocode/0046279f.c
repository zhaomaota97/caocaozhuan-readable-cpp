/* Ghidra pseudocode, not original source. Address: 0046279f */

void __fastcall FUN_0046279f(undefined4 *param_1)

{
  *param_1 = &PTR_FUN_00486f00;
  FUN_004628be((int)param_1);
  DAT_004b68c8 = DAT_004b68c8 + -1;
  if (DAT_004b68c8 == 0) {
    if (DAT_004b68cc != (void *)0x0) {
      FUN_004727f0(DAT_004b68cc,1);
    }
    DAT_004b68cc = (void *)0x0;
  }
  return;
}

