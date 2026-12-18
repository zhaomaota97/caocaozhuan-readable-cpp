/* Ghidra pseudocode, not original source. Address: 00406760 */

int __cdecl FUN_00406760(uint param_1)

{
  int iVar1;
  
  if (param_1 < 0x200) {
    iVar1 = FUN_00407757((int)(&DAT_004a1b68 + param_1 * 0x48));
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

