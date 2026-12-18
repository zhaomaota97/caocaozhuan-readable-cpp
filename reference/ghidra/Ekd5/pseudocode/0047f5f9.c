/* Ghidra pseudocode, not original source. Address: 0047f5f9 */

void __cdecl FUN_0047f5f9(int param_1,int param_2,void *param_3,int param_4)

{
  int _Val;
  
  if (param_4 == 7) {
    _Val = 0;
  }
  else {
    _Val = 0x10;
  }
  _memset(param_3,_Val,param_2 * param_1);
  return;
}

