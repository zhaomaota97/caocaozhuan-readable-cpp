/* Ghidra pseudocode, not original source. Address: 0040fd4a */

undefined4 __fastcall FUN_0040fd4a(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  
  uVar2 = *(undefined4 *)(param_1 + 0xc);
  do {
    cVar1 = **(char **)(param_1 + 0xc);
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  } while (cVar1 != '\0');
  return uVar2;
}

