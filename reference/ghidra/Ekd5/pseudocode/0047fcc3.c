/* Ghidra pseudocode, not original source. Address: 0047fcc3 */

uint __cdecl FUN_0047fcc3(byte *param_1,byte *param_2)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = *param_1;
  while( true ) {
    if (bVar1 == 0) {
      return (uint)(*param_2 != 0);
    }
    bVar1 = *param_2;
    bVar2 = *param_1;
    if (bVar1 >= bVar2 && bVar1 != bVar2) break;
    if (bVar1 < bVar2) {
      return 1;
    }
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    bVar1 = *param_1;
  }
  return 0xffffffff;
}

