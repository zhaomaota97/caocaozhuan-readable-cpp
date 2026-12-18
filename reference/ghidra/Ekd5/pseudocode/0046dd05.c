/* Ghidra pseudocode, not original source. Address: 0046dd05 */

void __fastcall FUN_0046dd05(int param_1)

{
  FUN_00403340(&DAT_004b1b18,2);
  FUN_0042c4e0();
  if (*(int *)(param_1 + 0x3c) == 0) {
    FUN_0047467a(&DAT_004b69b0,10,1);
  }
  else {
    FUN_0047467a(&DAT_004b69b0,9,1);
  }
  EndDialog(*(HWND *)(param_1 + 4),1);
  return;
}

