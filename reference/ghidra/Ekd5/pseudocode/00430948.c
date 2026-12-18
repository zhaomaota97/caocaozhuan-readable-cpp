/* Ghidra pseudocode, not original source. Address: 00430948 */

void __cdecl FUN_00430948(int param_1,uint param_2,uint param_3,int param_4,undefined1 param_5)

{
  undefined1 uVar1;
  undefined4 local_c;
  undefined4 local_8;
  
  for (local_8 = 0; local_8 < param_3; local_8 = local_8 + 1) {
    for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
      if (local_c % 2 == local_8 % 2) {
        if (param_4 == 0) {
          uVar1 = param_5;
          if (*(char *)(param_1 + local_8 * param_2 + local_c) == '\0') {
            uVar1 = 0;
          }
        }
        else {
          uVar1 = 0;
        }
        *(undefined1 *)(param_1 + local_8 * param_2 + local_c) = uVar1;
      }
    }
  }
  return;
}

