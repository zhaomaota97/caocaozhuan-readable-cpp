/* Ghidra pseudocode, not original source. Address: 004269a5 */

ushort __cdecl FUN_004269a5(ushort param_1,ushort param_2)

{
  if ((int)((ulonglong)param_2 % (ulonglong)(longlong)(int)(uint)param_1) != 0) {
    param_2 = (param_2 - (short)((ulonglong)param_2 % (ulonglong)(longlong)(int)(uint)param_1)) +
              param_1;
  }
  return param_2;
}

