/* Ghidra pseudocode, not original source. Address: 0047d308 */

int __cdecl FUN_0047d308(int param_1,int param_2)

{
  if (-1 < *(int *)(&DAT_004b8a48 + DAT_004bd044 * 4)) {
    param_2 = ((&DAT_004b9ae0)[DAT_004bd044] - param_2) + 0xf;
  }
  return (&DAT_004b9220)[DAT_004bd044] * param_2 + param_1 + DAT_004ba21c;
}

