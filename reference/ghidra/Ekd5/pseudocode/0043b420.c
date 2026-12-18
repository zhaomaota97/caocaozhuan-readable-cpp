/* Ghidra pseudocode, not original source. Address: 0043b420 */

undefined4 __cdecl FUN_0043b420(char *param_1,char *param_2)

{
  undefined4 local_8;
  
  if ((*param_1 == *param_2) && (param_1[1] == param_2[1])) {
    local_8 = 1;
  }
  else {
    local_8 = 0;
  }
  return local_8;
}

