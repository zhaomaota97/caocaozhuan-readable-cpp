/* Ghidra pseudocode, not original source. Address: 0047631d */

void __cdecl FUN_0047631d(uint param_1,uint param_2)

{
  int iVar1;
  byte *pbVar2;
  CHAR local_24 [32];
  
  wsprintfA(local_24,&DAT_0048ebb0,param_1 & 0xff,param_2 & 0xff);
  iVar1 = MulDiv(param_1 & 0xff,0x80,param_2 & 0xff);
  FUN_0047cae3(0x13);
  FUN_0041e5db();
  FUN_0047d1ca(7);
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1b4c0,0,4);
  FUN_0047d38d(8,0x12,pbVar2);
  FUN_0047dbc3(0,0,0x7f,DAT_0048691c + -1,2);
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1b550,0,4);
  FUN_0047d38d(8,0x12,pbVar2);
  FUN_0047dbc3(0,0,iVar1 + -1,DAT_0048691c + -1,2);
  FUN_0047d1f1(4,0x1f,0);
  FUN_0040ed36(&DAT_00492f38,4);
  MoveToXY(&DAT_00492f38,1,1);
  FUN_0040ec84(&DAT_00492f38,0x12);
  FUN_0040ecbc(&DAT_00492f38,0);
  FUN_0040faa0();
  FUN_0041e5f6();
  FUN_0047cae3(0);
  return;
}

