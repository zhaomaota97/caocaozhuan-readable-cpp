/* Ghidra pseudocode, not original source. Address: 0046871c */

void __fastcall FUN_0046871c(int param_1)

{
  void *this;
  uint uVar1;
  undefined4 local_8;
  
  this = (void *)FUN_00472f30(*(int *)(param_1 + 0x50));
  for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
    if (*(char *)(param_1 + 0x54 + local_8 * 8) != -1) {
      uVar1 = FUN_00407907(this,*(byte *)(param_1 + 0x54 + local_8 * 8));
      *(uint *)(param_1 + 0x58 + local_8 * 8) = uVar1;
    }
  }
  FUN_0046403f(param_1);
  return;
}

