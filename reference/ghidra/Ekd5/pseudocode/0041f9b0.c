/* Ghidra pseudocode, not original source. Address: 0041f9b0 */

uint __fastcall FUN_0041f9b0(void *param_1)

{
  byte bVar1;
  
  if (DAT_00497af4 == 0) {
    DAT_00497af4 = FUN_00419167(param_1,DAT_00497af0,0x400);
    if (DAT_00497af4 < 1) {
      return 0xffffffff;
    }
    DAT_00497aec = DAT_00497af0;
  }
  bVar1 = *DAT_00497aec;
  DAT_00497af4 = DAT_00497af4 + -1;
  DAT_00497aec = DAT_00497aec + 1;
  return (uint)bVar1;
}

