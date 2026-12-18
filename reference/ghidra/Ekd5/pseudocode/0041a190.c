/* Ghidra pseudocode, not original source. Address: 0041a190 */

bool __cdecl FUN_0041a190(int param_1)

{
  char cVar1;
  
  cVar1 = FUN_00418d80((int)(&DAT_004a1b68 + param_1 * 0x48));
  return (bool)('\x01' - (cVar1 != '\0'));
}

