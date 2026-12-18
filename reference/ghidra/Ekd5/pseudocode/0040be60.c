/* Ghidra pseudocode, not original source. Address: 0040be60 */

undefined * __cdecl FUN_0040be60(uint param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x200) {
    puVar1 = &DAT_004a1b68 + param_1 * 0x48;
  }
  else {
    puVar1 = (undefined *)0x0;
  }
  return puVar1;
}

