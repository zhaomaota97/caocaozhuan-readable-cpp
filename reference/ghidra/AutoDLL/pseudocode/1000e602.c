/* Ghidra pseudocode, not original source. Address: 1000e602 */


void __cdecl FUN_1000e602(undefined4 *param_1,int param_2)

{
  undefined4 *puVar1;
  
  puVar1 = param_1 + param_2;
  for (; param_1 != puVar1; param_1 = param_1 + 1) {
    FUN_1000a970((LPVOID)*param_1);
  }
  return;
}

