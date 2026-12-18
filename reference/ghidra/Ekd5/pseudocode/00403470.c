/* Ghidra pseudocode, not original source. Address: 00403470 */

void * __fastcall FUN_00403470(void *param_1)

{
  _memset(param_1,0,0xa0);
  _memset((void *)((int)param_1 + 0xa0),0,0xa0);
  return param_1;
}

