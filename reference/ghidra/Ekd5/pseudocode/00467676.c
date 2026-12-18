/* Ghidra pseudocode, not original source. Address: 00467676 */

char __cdecl FUN_00467676(uint param_1)

{
  bool bVar1;
  uint uVar2;
  undefined3 extraout_var;
  uint uVar3;
  undefined4 extraout_EDX;
  uint local_10;
  char local_8;
  
  uVar2 = FUN_0040c6ea((uint)(&DAT_004a1140 + param_1 * 0x19));
  local_8 = '\0';
  for (local_10 = 0; local_10 < 0xae; local_10 = local_10 + 1) {
    bVar1 = FUN_0041a190(local_10);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      uVar3 = FUN_004065f0(&DAT_004a1b68 + local_10 * 0x48,
                           CONCAT31((int3)((uint)extraout_EDX >> 8),(char)uVar2));
      if ((uVar3 & 0xff) == param_1) {
        local_8 = local_8 + '\x01';
      }
    }
  }
  return local_8;
}

