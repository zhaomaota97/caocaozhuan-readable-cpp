/* Ghidra pseudocode, not original source. Address: 00426bd5 */

void FUN_00426bd5(void)

{
  ushort uVar1;
  undefined *local_8;
  
  local_8 = &DAT_0049cf68;
  for (uVar1 = 0; uVar1 < 0x80; uVar1 = uVar1 + 1) {
    FUN_0042abf0((int)local_8);
    FUN_0042af50(local_8,0);
    FUN_004728a0(local_8,0);
    local_8 = local_8 + 0x40;
  }
  return;
}

