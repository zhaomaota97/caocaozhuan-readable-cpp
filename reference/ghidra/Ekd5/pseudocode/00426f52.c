/* Ghidra pseudocode, not original source. Address: 00426f52 */

void __cdecl FUN_00426f52(uint param_1)

{
  ushort uVar1;
  
  for (uVar1 = 0; uVar1 < 0xf; uVar1 = uVar1 + 1) {
    if (uVar1 == param_1) {
      (&DAT_00498060)[uVar1] = 0;
    }
    else if (((&DAT_0049efb0)[uVar1] != -1) && ((&DAT_00498060)[uVar1] != -1)) {
      (&DAT_00498060)[uVar1] = (&DAT_00498060)[uVar1] + '\x01';
    }
  }
  return;
}

