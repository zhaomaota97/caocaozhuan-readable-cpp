/* Ghidra pseudocode, not original source. Address: 100047d4 */


void __cdecl FUN_100047d4(undefined4 *param_1)

{
  if (*(char *)(param_1 + 1) != '\0') {
    thunk_FUN_1000a970((LPVOID)*param_1);
  }
  *(undefined1 *)(param_1 + 1) = 0;
  *param_1 = 0;
  return;
}

