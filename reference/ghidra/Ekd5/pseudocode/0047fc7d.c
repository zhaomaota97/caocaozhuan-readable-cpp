/* Ghidra pseudocode, not original source. Address: 0047fc7d */

char * __cdecl FUN_0047fc7d(char *param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = param_1;
  cVar1 = *param_2;
  while (cVar1 != '\0') {
    cVar1 = *param_2;
    param_2 = param_2 + 1;
    *param_1 = cVar1;
    param_1 = param_1 + 1;
    cVar1 = *param_2;
  }
  *param_1 = '\0';
  return pcVar2;
}

