/* Ghidra pseudocode, not original source. Address: 00479d12 */

void __fastcall FUN_00479d12(int *param_1)

{
  uint local_c;
  uint local_8;
  
  if (param_1[0x15] == 0) {
    local_c = FUN_004768c0();
  }
  else {
    local_c = FUN_0047980d(param_1[0x16]);
  }
  for (local_8 = 0; local_8 < local_c; local_8 = local_8 + 1) {
    FUN_00463d83(param_1,local_8,&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + local_8 * 4) * 0x48);
  }
  if (-1 < param_1[7]) {
    FUN_00464d2b(param_1,param_1[7],0);
  }
  FUN_004640cd(param_1);
  return;
}

