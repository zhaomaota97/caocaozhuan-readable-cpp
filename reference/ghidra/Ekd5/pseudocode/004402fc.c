/* Ghidra pseudocode, not original source. Address: 004402fc */

undefined4 __cdecl FUN_004402fc(uint param_1,byte param_2)

{
  byte bVar1;
  undefined2 *puVar2;
  undefined1 *puVar3;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint uVar4;
  byte bVar5;
  undefined2 local_c [2];
  uint local_8;
  
  puVar2 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  local_c[0] = *puVar2;
  FUN_0045f710(&local_8);
  uVar4 = (uint)param_2;
  if (uVar4 != 0xff) {
    for (bVar5 = 0; bVar5 < 4; bVar5 = bVar5 + 1) {
      puVar3 = FUN_004359f5((undefined1 *)local_c,CONCAT31((int3)(uVar4 >> 8),bVar5));
      FUN_004065a0(&local_8,puVar3);
      uVar4 = extraout_ECX;
      if (((local_8 & 0xff) != 0xff) &&
         (bVar1 = FUN_00435884((byte *)&local_8), uVar4 = extraout_ECX_00, bVar1 == param_2)) {
        return 1;
      }
    }
  }
  return 0;
}

