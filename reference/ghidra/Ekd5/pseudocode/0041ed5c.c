/* Ghidra pseudocode, not original source. Address: 0041ed5c */

void __cdecl FUN_0041ed5c(int param_1,int param_2,int param_3)

{
  undefined1 uVar1;
  undefined4 local_10;
  undefined4 local_8;
  
  local_10 = param_3 / 2;
  while (local_10 = local_10 + -1, -1 < local_10) {
    for (local_8 = 0; local_8 < param_2; local_8 = local_8 + 1) {
      uVar1 = *(undefined1 *)(param_1 + local_8 + local_10 * param_2);
      *(undefined1 *)(param_1 + local_8 + local_10 * param_2) =
           *(undefined1 *)(param_1 + local_8 + ((param_3 - local_10) + -1) * param_2);
      *(undefined1 *)(param_1 + local_8 + ((param_3 - local_10) + -1) * param_2) = uVar1;
    }
  }
  return;
}

