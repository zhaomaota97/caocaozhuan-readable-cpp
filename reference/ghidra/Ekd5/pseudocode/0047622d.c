/* Ghidra pseudocode, not original source. Address: 0047622d */

void __cdecl FUN_0047622d(char *param_1)

{
  int iVar1;
  byte *pbVar2;
  uint uVar3;
  
  iVar1 = DAT_00486908 / 2;
  FUN_0047cae3(0x12);
  FUN_0041e5db();
  FUN_0047d1ca(7);
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1b4c0,0,4);
  FUN_0047d38d(8,0x12,pbVar2);
  FUN_0047dbc3(0,0,DAT_00486908 + -1,DAT_0048690c + -1,2);
  FUN_0047d1f1(4,0x1f,0);
  uVar3 = FUN_0047fc5a(param_1);
  FUN_0040ed36(&DAT_00492f38,4);
  MoveToXY(&DAT_00492f38,((int)(iVar1 + (iVar1 >> 0x1f & 7U)) >> 3) - (uVar3 >> 1),1);
  FUN_0040ec84(&DAT_00492f38,0x12);
  FUN_0040ecbc(&DAT_00492f38,0);
  FUN_0040faa0();
  FUN_0041e5f6();
  FUN_0047cae3(0);
  return;
}

