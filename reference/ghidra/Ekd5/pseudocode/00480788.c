/* Ghidra pseudocode, not original source. Address: 00480788 */

void FUN_00480788(byte *param_1,int param_2)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  
  if (DAT_004bcc3c == 1) {
    if (param_2 == 0) {
      iVar3 = 0x10;
      do {
        pbVar1 = param_1 + 1;
        iVar2 = ((uint)*param_1 * 0x100 + (uint)*pbVar1) * 2;
        *param_1 = (byte)((uint)iVar2 >> 8) | *param_1;
        *pbVar1 = *pbVar1 | (byte)iVar2;
        param_1 = param_1 + 2;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    else {
      iVar3 = 0x10;
      do {
        *param_1 = *param_1 << 1 | *param_1;
        param_1 = param_1 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  return;
}

