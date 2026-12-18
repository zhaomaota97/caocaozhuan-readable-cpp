/* Ghidra pseudocode, not original source. Address: 0047f220 */

void __cdecl FUN_0047f220(undefined2 param_1)

{
  if (DAT_004bc01c < 0x10) {
    *(undefined2 *)(&DAT_004ba3c0 + DAT_004bc020 * 2) = param_1;
    DAT_004bc020 = DAT_004bc020 + 1 & 0xf;
    DAT_004bc01c = DAT_004bc01c + 1;
  }
  return;
}

