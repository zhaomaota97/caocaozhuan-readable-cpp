/* Ghidra pseudocode, not original source. Address: 0047fbc3 */

byte * __cdecl FUN_0047fbc3(uint param_1,byte *param_2,uint param_3)

{
  byte *pbVar1;
  
  pbVar1 = param_2;
  if (((int)param_1 < 0) && (param_3 == 10)) {
    pbVar1 = param_2 + 1;
    *param_2 = 0x2d;
    param_1 = -param_1;
  }
  FUN_0047fbf4(param_1,pbVar1,param_3);
  return param_2;
}

