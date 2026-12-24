/* Ghidra pseudocode, not original source. Address: 10002361 */


int __cdecl FUN_10002361(int param_1,_EXCEPTION_POINTERS *param_2)

{
  int iVar1;
  
  if (param_1 == -0x1f928c9d) {
    iVar1 = __XcptFilter(0xe06d7363,param_2);
    return iVar1;
  }
  return 0;
}

