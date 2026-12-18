/* Ghidra pseudocode, not original source. Address: 0047ea7b */

void __cdecl FUN_0047ea7b(uint *param_1,undefined4 *param_2)

{
  while (DAT_004bc01c == 0) {
    FUN_0047eac4();
  }
  *param_1 = (uint)*(ushort *)(&DAT_004ba3c0 + DAT_004bc024 * 2);
  *param_2 = 0;
  DAT_004bc01c = DAT_004bc01c + -1;
  DAT_004bc024 = DAT_004bc024 + 1 & 0xf;
  return;
}

