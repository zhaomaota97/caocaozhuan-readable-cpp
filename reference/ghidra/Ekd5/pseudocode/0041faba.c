/* Ghidra pseudocode, not original source. Address: 0041faba */

int __fastcall FUN_0041faba(void *param_1)

{
  int iVar1;
  short local_10;
  uint local_8;
  
  local_8 = 0;
  local_10 = 0;
  do {
    iVar1 = FUN_0041fa24(param_1,1);
    if (iVar1 == -1) {
      return -1;
    }
    local_8 = iVar1 + local_8 * 2;
    local_10 = local_10 + 1;
  } while ((local_8 & 1) != 0);
  iVar1 = FUN_0041fa24(param_1,(int)local_10);
  if (iVar1 == -1) {
    iVar1 = -1;
  }
  else {
    iVar1 = local_8 + iVar1;
  }
  return iVar1;
}

