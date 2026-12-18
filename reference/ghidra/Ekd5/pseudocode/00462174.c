/* Ghidra pseudocode, not original source. Address: 00462174 */

void __cdecl FUN_00462174(LPSTR param_1,int param_2)

{
  int iVar1;
  
  if ((param_2 != 0xff) &&
     (iVar1 = FUN_0040c76e((uint)(&DAT_004a1140 + param_2 * 0x19)), iVar1 != 0)) {
    FUN_00461ef3(param_1,param_2);
    return;
  }
  wsprintfA(param_1,&DAT_004b6904);
  return;
}

