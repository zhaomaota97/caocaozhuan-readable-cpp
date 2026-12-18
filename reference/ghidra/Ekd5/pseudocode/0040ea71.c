/* Ghidra pseudocode, not original source. Address: 0040ea71 */

int __cdecl FUN_0040ea71(int *param_1)

{
  undefined4 local_c;
  
  local_c = 0;
  while (*(byte *)*param_1 - 0x30 < 10) {
    local_c = local_c * 10 + (*(byte *)*param_1 - 0x30);
    *param_1 = *param_1 + 1;
  }
  return local_c;
}

