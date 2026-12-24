/* Ghidra pseudocode, not original source. Address: 1000e86f */


bool __cdecl FUN_1000e86f(char *param_1,int param_2)

{
  if (param_2 == 0) {
    return true;
  }
  for (; *param_1 == '0'; param_1 = param_1 + 1) {
  }
  return *param_1 != '\0';
}

