/* Ghidra pseudocode, not original source. Address: 0047650f */

void __cdecl FUN_0047650f(char *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  
  bVar1 = FUN_0040b922();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    iVar2 = DAT_00486908 + (DAT_00486908 >> 0x1f & 7U);
    iVar3 = FUN_0047fc5a(param_1);
    FUN_0047cae3(0x12);
    FUN_0041e5db();
    FUN_0047d1ca(7);
    pbVar4 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1b4c0,0,4);
    FUN_0047d38d(8,0x12,pbVar4);
    FUN_0047dbc3(0,0,DAT_00486908 + -1,DAT_0048690c + -1,2);
    FUN_0047d1f1(4,0x1f,0);
    FUN_0040ed36(&DAT_00492f38,4);
    MoveToXY(&DAT_00492f38,(uint)((iVar2 >> 3) - iVar3) >> 1,1);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0040ecbc(&DAT_00492f38,0);
    FUN_0040faa0();
    FUN_0041e5f6();
    FUN_0047cae3(0);
    FUN_00475fc7(&DAT_004b6a98,0);
  }
  return;
}

