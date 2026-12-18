/* Ghidra pseudocode, not original source. Address: 004179a5 */

byte * FUN_004179a5(byte *param_1,byte *param_2)

{
  byte *pbVar1;
  
  pbVar1 = param_1;
  while (*param_2 != 0) {
    if (*param_2 < 0x20) {
      if ((*param_2 == 10) && (param_2[1] == 0x26)) break;
      *param_1 = *param_2;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
    }
    else {
      *param_1 = *param_2;
      param_1[1] = param_2[1];
      param_1 = param_1 + 2;
      param_2 = param_2 + 2;
    }
  }
  *param_1 = 0;
  return pbVar1;
}

