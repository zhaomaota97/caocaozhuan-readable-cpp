/* Ghidra pseudocode, not original source. Address: 004017af */

void __fastcall FUN_004017af(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int local_14;
  int local_10;
  
  for (local_10 = 1; local_10 < (int)(uint)*(byte *)(param_1 + 0x2a4); local_10 = local_10 + 1) {
    for (local_14 = local_10;
        (0 < local_14 &&
        ((*(int *)(param_1 + 800 + local_14 * 8) < *(int *)(param_1 + 0x318 + local_14 * 8) ||
         ((*(int *)(param_1 + 800 + local_14 * 8) == *(int *)(param_1 + 0x318 + local_14 * 8) &&
          (*(int *)(param_1 + 0x31c + local_14 * 8) < *(int *)(param_1 + 0x314 + local_14 * 8)))))))
        ; local_14 = local_14 + -1) {
      uVar1 = *(undefined4 *)(param_1 + 0x314 + local_14 * 8);
      uVar2 = *(undefined4 *)(param_1 + 0x318 + local_14 * 8);
      *(undefined4 *)(param_1 + 0x314 + local_14 * 8) =
           *(undefined4 *)(param_1 + 0x31c + local_14 * 8);
      *(undefined4 *)(param_1 + 0x318 + local_14 * 8) =
           *(undefined4 *)(param_1 + 800 + local_14 * 8);
      *(undefined4 *)(param_1 + 0x31c + local_14 * 8) = uVar1;
      *(undefined4 *)(param_1 + 800 + local_14 * 8) = uVar2;
    }
  }
  return;
}

