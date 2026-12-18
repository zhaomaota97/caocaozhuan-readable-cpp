/* Ghidra pseudocode, not original source. Address: 00453913 */

void __cdecl FUN_00453913(undefined4 param_1)

{
  byte bVar1;
  
  for (bVar1 = 0; bVar1 < 4; bVar1 = bVar1 + 1) {
    FUN_00453840((char)param_1 + (char)*(undefined4 *)(&DAT_0048e250 + (uint)bVar1 * 8),
                 (char)((uint)param_1 >> 8) + (char)*(undefined4 *)(&DAT_0048e254 + (uint)bVar1 * 8)
                );
  }
  return;
}

