/* Ghidra pseudocode, not original source. Address: 0040f9cf */

int __cdecl FUN_0040f9cf(void *param_1,byte *param_2)

{
  byte bVar1;
  int local_8;
  
  local_8 = 0;
  do {
    if (*param_2 == 0) {
      return local_8;
    }
    bVar1 = *param_2;
    param_2 = param_2 + 1;
    local_8 = FUN_0040edc0(param_1,bVar1);
  } while (local_8 == 0);
  return local_8;
}

