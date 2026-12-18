/* Ghidra pseudocode, not original source. Address: 00483e20 */

bool __cdecl FUN_00483e20(void *param_1,UINT_PTR param_2)

{
  BOOL BVar1;
  
  BVar1 = IsBadReadPtr(param_1,param_2);
  return BVar1 == 0;
}

