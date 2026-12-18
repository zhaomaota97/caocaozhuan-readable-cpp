/* Ghidra pseudocode, not original source. Address: 00427f8e */

void FUN_00427f8e(void)

{
  short sVar1;
  ushort *local_8;
  
  local_8 = &DAT_0049f1c0;
  sVar1 = 4000;
  do {
    *local_8 = (*local_8 & 2) >> 1;
    local_8 = local_8 + 1;
    sVar1 = sVar1 + -1;
  } while (sVar1 != 0);
  return;
}

