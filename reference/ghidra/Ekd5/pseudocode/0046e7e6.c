/* Ghidra pseudocode, not original source. Address: 0046e7e6 */

int * __cdecl FUN_0046e7e6(int param_1)

{
  char *pcVar1;
  int *local_8;
  
  local_8 = (int *)FUN_00462904(param_1);
  if (local_8 != (int *)0x0) {
    pcVar1 = (char *)(**(code **)(*local_8 + 0xc))();
    if (pcVar1 != s_RCANCEL_DLG_OWNER_00486a98) {
      local_8 = (int *)0x0;
    }
  }
  return local_8;
}

