/* Ghidra pseudocode, not original source. Address: 004836e0 */

int __cdecl FUN_004836e0(int param_1)

{
  int iVar1;
  bool bVar2;
  
  if (param_1 == -2) {
    DAT_004bd004 = 1;
                    /* WARNING: Could not recover jumptable at 0x004836fd. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetOEMCP();
    return iVar1;
  }
  if (param_1 == -3) {
    DAT_004bd004 = 1;
                    /* WARNING: Could not recover jumptable at 0x00483712. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetACP();
    return iVar1;
  }
  bVar2 = param_1 == -4;
  if (bVar2) {
    param_1 = DAT_004bccd0;
  }
  DAT_004bd004 = (uint)bVar2;
  return param_1;
}

