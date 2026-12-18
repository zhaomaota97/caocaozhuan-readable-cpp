/* Ghidra pseudocode, not original source. Address: 0047fbf4 */

byte * __cdecl FUN_0047fbf4(uint param_1,byte *param_2,uint param_3)

{
  byte bVar1;
  char cVar2;
  
  if (param_3 <= param_1) {
    param_2 = FUN_0047fbf4(param_1 / param_3,param_2,param_3);
  }
  cVar2 = (char)(param_1 % param_3);
  bVar1 = cVar2 + 0x30;
  *param_2 = bVar1;
  if (0x39 < bVar1) {
    *param_2 = cVar2 + 0x57;
  }
  param_2[1] = 0;
  return param_2 + 1;
}

