/* Ghidra pseudocode, not original source. Address: 00427e77 */

void FUN_00427e77(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined *local_8;
  
  DAT_00498074 = 0;
  local_8 = &DAT_0049cf68;
  for (uVar1 = 0; uVar1 < 0x80; uVar1 = uVar1 + 1) {
    uVar2 = FUN_00418e50((int)local_8);
    if ((uVar2 & 0x8001) == 0x8001) {
      (&DAT_0049efc0)[DAT_00498074] = local_8;
      DAT_00498074 = DAT_00498074 + 1;
    }
    local_8 = local_8 + 0x40;
  }
  return;
}

