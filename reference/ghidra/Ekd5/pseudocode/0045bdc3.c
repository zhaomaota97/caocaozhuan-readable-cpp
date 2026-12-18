/* Ghidra pseudocode, not original source. Address: 0045bdc3 */

void __cdecl FUN_0045bdc3(int param_1,int param_2,undefined *param_3,int param_4,undefined4 param_5)

{
  undefined1 uVar1;
  int iVar2;
  int local_10;
  int local_c;
  
  for (local_c = 1; local_c < param_2; local_c = local_c + 1) {
    local_10 = local_c;
    while ((0 < local_10 &&
           (((iVar2 = (*(code *)param_3)(CONCAT31((int3)((uint)(param_1 + local_10) >> 8),
                                                  *(undefined1 *)(param_1 + local_10 + -1)),
                                         *(undefined1 *)(param_1 + local_10),param_5), param_4 != 0
             && (iVar2 < 0)) || ((param_4 == 0 && (0 < iVar2))))))) {
      uVar1 = *(undefined1 *)(param_1 + local_10 + -1);
      *(undefined1 *)(param_1 + local_10 + -1) = *(undefined1 *)(param_1 + local_10);
      *(undefined1 *)(param_1 + local_10) = uVar1;
      local_10 = local_10 + -1;
    }
  }
  return;
}

