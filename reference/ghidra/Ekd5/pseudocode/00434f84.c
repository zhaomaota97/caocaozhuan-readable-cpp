/* Ghidra pseudocode, not original source. Address: 00434f84 */

void FUN_00434f84(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  undefined3 extraout_var;
  undefined4 extraout_EDX;
  undefined4 uVar5;
  undefined4 extraout_EDX_00;
  
  bVar1 = FUN_00477adc((ushort *)&DAT_004a4790);
  DAT_004b2c14 = &DAT_004b2c50 + (uint)bVar1 * 0x24;
  bVar1 = FUN_00477adc((ushort *)&DAT_004a1b68);
  DAT_004b2c0c = &DAT_004b2c50 + (uint)bVar1 * 0x24;
  bVar1 = FUN_00477adc((ushort *)&DAT_004a2468);
  DAT_004b2c04 = &DAT_004b2c50 + (uint)bVar1 * 0x24;
  puVar4 = (undefined1 *)FUN_00403360((int)DAT_004b2c14);
  FUN_004065a0(&DAT_004b2c18,puVar4);
  DAT_004b2c10 = '\0';
  DAT_004b2c08 = 1;
  uVar5 = extraout_EDX;
  for (bVar1 = 0; bVar1 < 3; bVar1 = bVar1 + 1) {
    cVar2 = FUN_0041a284(CONCAT31((int3)((uint)uVar5 >> 8),bVar1));
    if (cVar2 != '\0') {
      DAT_004b2c10 = DAT_004b2c10 + '\x01';
    }
    uVar5 = extraout_EDX_00;
  }
  bVar1 = 0;
  while( true ) {
    if (0x67 < bVar1) {
      return;
    }
    uVar3 = FUN_00409600((int)(&DAT_004a1140 + (uint)bVar1 * 0x19));
    if ((CONCAT31(extraout_var,uVar3) != 0) && (cVar2 = FUN_0041a284(bVar1 + 3), cVar2 == '\0'))
    break;
    bVar1 = bVar1 + 1;
  }
  DAT_004b2c08 = 0;
  return;
}

