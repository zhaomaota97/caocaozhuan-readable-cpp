/* Ghidra pseudocode, not original source. Address: 00429c95 */

void FUN_00429c95(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  uint uVar4;
  ushort *local_8;
  
  local_8 = (ushort *)FUN_00426aa8(0);
  for (uVar1 = 0; uVar1 < 0x80; uVar1 = uVar1 + 1) {
    uVar2 = FUN_00418e50((int)local_8);
    if ((uVar2 & 0x8000) != 0) {
      sVar3 = FUN_00418e70((int)local_8);
      if (sVar3 == 2) {
        uVar4 = FUN_0042a361(local_8);
        if ((uVar4 & 0xffff) == 0xffff) {
          FUN_00429d44(local_8);
        }
      }
      else {
        FUN_00429d44(local_8);
      }
    }
    local_8 = local_8 + 0x20;
  }
  return;
}

