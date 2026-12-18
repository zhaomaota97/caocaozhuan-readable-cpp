/* Ghidra pseudocode, not original source. Address: 00409bf2 */

undefined4 __fastcall FUN_00409bf2(int *param_1)

{
  undefined4 uVar1;
  
  if (*param_1 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(undefined4 *)(*param_1 + 4);
  }
  return uVar1;
}

