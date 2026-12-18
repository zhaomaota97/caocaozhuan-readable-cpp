/* Ghidra pseudocode, not original source. Address: 0047fda3 */

int __cdecl FUN_0047fda3(undefined4 *param_1)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  
  iVar2 = 0;
  bVar1 = *(byte *)*param_1;
  if (bVar1 == 0x2a) {
    iVar2 = -1;
    *param_1 = (byte *)*param_1 + 1;
  }
  else {
    while (0x2f < bVar1) {
      bVar1 = *(byte *)*param_1;
      if (0x39 < bVar1) {
        return iVar2;
      }
      pbVar3 = (byte *)*param_1 + 1;
      iVar2 = (bVar1 - 0x30) + iVar2 * 10;
      *param_1 = pbVar3;
      bVar1 = *pbVar3;
    }
  }
  return iVar2;
}

