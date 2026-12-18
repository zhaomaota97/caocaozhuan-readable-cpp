/* Ghidra pseudocode, not original source. Address: 0042f090 */

void __cdecl FUN_0042f090(char *param_1,uint param_2)

{
  char local_10 [8];
  char *local_8;
  
  for (; *param_1 != '\0'; param_1 = param_1 + 1) {
  }
  local_8 = local_10;
  do {
    *local_8 = (char)((ulonglong)param_2 % 10) + '0';
    local_8 = local_8 + 1;
    param_2 = param_2 / 10;
  } while (param_2 != 0);
  do {
    local_8 = local_8 + -1;
    *param_1 = *local_8;
    param_1 = param_1 + 1;
  } while (local_8 != local_10);
  *param_1 = '\0';
  return;
}

