/* Ghidra pseudocode, not original source. Address: 0046e77e */

void __fastcall FUN_0046e77e(int param_1)

{
  if (*(int *)(param_1 + 0xc) != 0) {
    FUN_0046e77e(*(int *)(param_1 + 0xc));
    if (*(void **)(param_1 + 0xc) != (void *)0x0) {
      FUN_00473110(*(void **)(param_1 + 0xc),1);
    }
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  FUN_0046e749(param_1);
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}

