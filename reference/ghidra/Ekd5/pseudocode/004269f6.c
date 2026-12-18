/* Ghidra pseudocode, not original source. Address: 004269f6 */

ushort __cdecl FUN_004269f6(uint param_1,ushort param_2)

{
  if ((int)((ulonglong)param_2 % (ulonglong)(longlong)(int)(param_1 & 0xffff)) != 0) {
    param_2 = param_2 - (short)((ulonglong)param_2 % (ulonglong)(longlong)(int)(param_1 & 0xffff));
  }
  return param_2;
}

