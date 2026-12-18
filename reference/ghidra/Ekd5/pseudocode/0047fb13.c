/* Ghidra pseudocode, not original source. Address: 0047fb13 */

uint __cdecl FUN_0047fb13(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if (1 < param_1) {
    uVar1 = FUN_0047fae7();
    uVar1 = uVar1 % param_1;
  }
  return uVar1;
}

