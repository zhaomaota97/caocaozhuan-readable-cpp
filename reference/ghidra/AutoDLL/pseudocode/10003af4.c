/* Ghidra pseudocode, not original source. Address: 10003af4 */


char * __fastcall FUN_10003af4(int param_1)

{
  char *pcVar1;
  
  pcVar1 = "Unknown exception";
  if (*(int *)(param_1 + 4) != 0) {
    pcVar1 = *(char **)(param_1 + 4);
  }
  return pcVar1;
}

