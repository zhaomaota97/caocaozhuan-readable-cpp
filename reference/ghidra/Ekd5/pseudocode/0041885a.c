/* Ghidra pseudocode, not original source. Address: 0041885a */

uint FUN_0041885a(void)

{
  byte bVar1;
  uint uVar2;
  byte bVar3;
  byte bVar4;
  uint local_24;
  uint local_18;
  byte abStack_14 [16];
  
  local_18 = 0;
  bVar3 = 0;
  while (*(int *)(&DAT_0048b350 + (uint)bVar3 * 4) != 0xffff) {
    bVar3 = bVar3 + 1;
  }
  uVar2 = (int)(uint)bVar3 >> 2;
  for (bVar4 = 0; bVar4 < bVar3; bVar4 = bVar4 + 1) {
    bVar1 = FUN_004065d0((int)(&DAT_004a1b68 + *(int *)(&DAT_0048b350 + (uint)bVar4 * 4) * 0x48));
    abStack_14[bVar4] = bVar1;
  }
  for (bVar4 = 0; local_24 = uVar2, bVar4 < bVar3; bVar4 = bVar4 + 1) {
    local_24 = 0;
    while ((int)local_24 < (int)(bVar3 - 1)) {
      if (abStack_14[local_24] < abStack_14[local_24 + 1]) {
        bVar1 = abStack_14[local_24];
        abStack_14[local_24] = abStack_14[local_24 + 1];
        abStack_14[local_24 + 1] = bVar1;
      }
      local_24 = (uint)(byte)((char)local_24 + 1);
    }
  }
  while ((int)local_24 < (int)(bVar3 - uVar2)) {
    local_18 = local_18 + abStack_14[local_24];
    local_24 = (uint)(byte)((char)local_24 + 1);
  }
  return local_18 / ((uint)bVar3 + uVar2 * -2);
}

