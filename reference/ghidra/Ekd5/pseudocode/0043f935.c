/* Ghidra pseudocode, not original source. Address: 0043f935 */

char __fastcall FUN_0043f935(int *param_1)

{
  char cVar1;
  
  cVar1 = FUN_00418d80((int)(&DAT_004a1b68 + *param_1 * 0x48));
  if ((cVar1 != '\0') && (cVar1 != -1)) {
    FUN_0040dfb0(&DAT_004a1b68 + *param_1 * 0x48,0xff);
    cVar1 = -1;
  }
  return cVar1;
}

