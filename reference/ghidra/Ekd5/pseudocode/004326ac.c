/* Ghidra pseudocode, not original source. Address: 004326ac */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004326ac(void)

{
  undefined4 uVar1;
  byte bVar2;
  byte bVar3;
  uint local_10;
  uint local_c;
  
  DAT_004b2b28 = 0;
  for (local_c = 0; local_c < 0x19; local_c = local_c + 1) {
    *(uint *)(&DAT_004b2b30 + local_c * 4) = local_c + 1;
  }
  for (local_c = 0; local_c < 0x19; local_c = local_c + 1) {
    for (local_10 = 0; local_10 < 0x18; local_10 = local_10 + 1) {
      bVar2 = FUN_004327a0((int)(&DAT_004a1b68 + *(int *)(&DAT_004b2b30 + local_10 * 4) * 0x48));
      bVar3 = FUN_004327a0((int)(&DAT_004a1b68 + *(int *)(&DAT_004b2b34 + local_10 * 4) * 0x48));
      if (bVar2 < bVar3) {
        uVar1 = *(undefined4 *)(&DAT_004b2b30 + local_10 * 4);
        *(undefined4 *)(&DAT_004b2b30 + local_10 * 4) =
             *(undefined4 *)(&DAT_004b2b34 + local_10 * 4);
        *(undefined4 *)(&DAT_004b2b34 + local_10 * 4) = uVar1;
      }
    }
  }
  _DAT_004b2b94 = 0;
  return;
}

