/* Ghidra pseudocode, not original source. Address: 00481000 */

undefined4 __cdecl FUN_00481000(undefined4 param_1)

{
  int iVar1;
  
  if (DAT_004bcc48 != (code *)0x0) {
    iVar1 = (*DAT_004bcc48)(param_1);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

