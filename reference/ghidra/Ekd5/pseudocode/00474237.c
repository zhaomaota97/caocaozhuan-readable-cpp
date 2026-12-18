/* Ghidra pseudocode, not original source. Address: 00474237 */

undefined4 __fastcall FUN_00474237(byte *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  uint local_8;
  
  local_8 = 0;
  while( true ) {
    if (*param_1 <= local_8) {
      return 0;
    }
    bVar1 = FUN_00474330((int)(param_1 + local_8 * 0x18 + 8));
    if (CONCAT31(extraout_var,bVar1) != 0) break;
    local_8 = local_8 + 1;
  }
  return 1;
}

