/* Ghidra pseudocode, not original source. Address: 0047fab5 */

uint __cdecl FUN_0047fab5(byte param_1,byte param_2,byte param_3)

{
  uint uVar1;
  
  uVar1 = (uint)param_2 + (uint)param_1;
  if ((uint)param_3 <= (uint)param_2 + (uint)param_1) {
    uVar1 = (uint)param_3;
  }
  return uVar1;
}

