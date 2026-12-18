/* Ghidra pseudocode, not original source. Address: 0042c5c6 */

int __cdecl FUN_0042c5c6(int param_1)

{
  int iVar1;
  
  while( true ) {
    if (param_1 == 0) {
      return 0;
    }
    iVar1 = FUN_0042c56b();
    if (iVar1 != 0) break;
    FUN_0042c522(1);
    param_1 = param_1 + -1;
  }
  return iVar1;
}

