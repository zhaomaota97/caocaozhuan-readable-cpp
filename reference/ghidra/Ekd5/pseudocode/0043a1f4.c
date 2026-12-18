/* Ghidra pseudocode, not original source. Address: 0043a1f4 */

bool __fastcall FUN_0043a1f4(uint *param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  undefined *puVar4;
  undefined4 extraout_EDX;
  
  puVar4 = &DAT_004a1b68 + *param_1 * 0x48;
  if (param_1[4] == 0) {
    cVar1 = '\0';
  }
  else if (*param_1 < 0xae) {
    iVar2 = FUN_0040721b(puVar4,param_1);
    cVar1 = '\x01' - ((uint)(iVar2 << 1) / 5 < param_1[4]);
  }
  else {
    cVar1 = FUN_00406610((int)puVar4);
    if ((cVar1 != '1') && (uVar3 = FUN_004077d0((int)puVar4), (uVar3 & 0xff) != 0x32)) {
      uVar3 = FUN_0040721b(puVar4,extraout_EDX);
      return (bool)('\x01' - (uVar3 / 5 < param_1[4]));
    }
    cVar1 = '\0';
  }
  return (bool)cVar1;
}

