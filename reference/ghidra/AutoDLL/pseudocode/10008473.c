/* Ghidra pseudocode, not original source. Address: 10008473 */


void __fastcall FUN_10008473(void *param_1)

{
  if ((*(uint *)((int)param_1 + 0x1c) >> 5 & 1) != 0) {
    *(uint *)((int)param_1 + 0x1c) = *(uint *)((int)param_1 + 0x1c) | 0x80;
  }
  FUN_10006c28(param_1);
  return;
}

