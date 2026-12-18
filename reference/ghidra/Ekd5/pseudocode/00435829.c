/* Ghidra pseudocode, not original source. Address: 00435829 */

void __cdecl FUN_00435829(byte param_1,byte param_2)

{
  byte bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_004351da(param_1,param_2,0,1,0);
  if (CONCAT31(extraout_var,bVar1) == 1) {
    FUN_0043fd34(&DAT_004b2c50 + (uint)param_1 * 0x24,1);
  }
  else {
    FUN_0043fd34(&DAT_004b2c50 + (uint)param_1 * 0x24,0);
  }
  return;
}

