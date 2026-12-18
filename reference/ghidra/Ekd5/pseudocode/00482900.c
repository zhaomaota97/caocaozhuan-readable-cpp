/* Ghidra pseudocode, not original source. Address: 00482900 */

void __cdecl FUN_00482900(int param_1)

{
  int *piVar1;
  uint dwBytes;
  
  dwBytes = param_1 + 0xfU & 0xfffffff0;
  if ((dwBytes <= DAT_0049158c) &&
     (piVar1 = FUN_00484200(param_1 + 0xfU >> 4), piVar1 != (int *)0x0)) {
    return;
  }
  HeapAlloc(DAT_004bd764,0,dwBytes);
  return;
}

