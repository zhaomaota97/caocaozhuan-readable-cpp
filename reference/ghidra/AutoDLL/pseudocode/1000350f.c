/* Ghidra pseudocode, not original source. Address: 1000350f */


void FUN_1000350f(void)

{
  uint *puVar1;
  
  puVar1 = (uint *)FUN_10002ea0();
  *puVar1 = *puVar1 | 0x24;
  puVar1[1] = puVar1[1];
  puVar1 = (uint *)FUN_10003509();
  *puVar1 = *puVar1 | 2;
  puVar1[1] = puVar1[1];
  return;
}

