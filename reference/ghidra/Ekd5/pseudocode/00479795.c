/* Ghidra pseudocode, not original source. Address: 00479795 */

void __cdecl FUN_00479795(int param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_0040b922();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    DAT_004b7504 = FUN_00479694(param_1);
  }
  else {
    FUN_0047980d(1);
    DAT_004b7504 = FUN_00479694(param_1);
    if (DAT_004b7504 == 0xffff) {
      FUN_0047980d(0);
      DAT_004b7504 = FUN_00479694(param_1);
    }
  }
  FUN_00479728(*(uint *)(&DAT_004b6cf0 + DAT_004b7504 * 4));
  return;
}

