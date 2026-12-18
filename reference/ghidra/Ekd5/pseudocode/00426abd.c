/* Ghidra pseudocode, not original source. Address: 00426abd */

void __fastcall FUN_00426abd(undefined4 param_1,undefined4 param_2)

{
  short sVar1;
  
  sVar1 = DAT_0049cee4;
  if (DAT_0049cee4 == -1) {
    sVar1 = 0x80;
  }
  FUN_00426aa8(CONCAT22((short)((uint)param_2 >> 0x10),sVar1));
  return;
}

