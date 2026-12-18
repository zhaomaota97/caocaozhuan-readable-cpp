/* Ghidra pseudocode, not original source. Address: 00483e40 */

bool __cdecl FUN_00483e40(LPVOID param_1,UINT_PTR param_2)

{
  BOOL BVar1;
  
  BVar1 = IsBadWritePtr(param_1,param_2);
  return BVar1 == 0;
}

