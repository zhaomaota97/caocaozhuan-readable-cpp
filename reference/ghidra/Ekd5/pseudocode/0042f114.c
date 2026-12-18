/* Ghidra pseudocode, not original source. Address: 0042f114 */

void __cdecl FUN_0042f114(undefined1 *param_1,uint param_2)

{
  char *pcVar1;
  byte bVar2;
  char local_14 [12];
  char *local_8;
  
  local_14[0] = '\0';
  FUN_0042f090(local_14,param_2);
  local_8 = param_1;
  for (bVar2 = 0; pcVar1 = local_8, local_14[bVar2] != '\0'; bVar2 = bVar2 + 1) {
    *local_8 = 0xa2;
    local_8 = local_8 + 1;
    *local_8 = local_14[bVar2] + '\x7f';
    local_8 = pcVar1 + 2;
  }
  *local_8 = 0;
  return;
}

