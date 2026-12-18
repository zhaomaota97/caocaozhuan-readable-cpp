/* Ghidra pseudocode, not original source. Address: 0047fde2 */

int __cdecl FUN_0047fde2(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (*(char *)*param_1 == '.') {
    *param_1 = (char *)*param_1 + 1;
    iVar1 = FUN_0047fda3(param_1);
  }
  return iVar1;
}

