/* Ghidra pseudocode, not original source. Address: 0040a778 */

bool __fastcall FUN_0040a778(int *param_1)

{
  bool bVar1;
  
  if (*param_1 == 0) {
    bVar1 = false;
  }
  else {
    bVar1 = 0 < *(int *)(*param_1 + 8);
  }
  return bVar1;
}

