/* Ghidra pseudocode, not original source. Address: 00460bcb */

int FUN_00460bcb(undefined4 param_1,int param_2)

{
  int iVar1;
  
  FUN_0047cae3(9);
  FUN_0047d1ca(7);
  FUN_0041e5db();
  MoveToXY(&DAT_00492f38,1,2);
  FUN_0040ec84(&DAT_00492f38,0x1f);
  FUN_0040ecbc(&DAT_00492f38,0x12);
  FUN_0040faa0();
  iVar1 = param_2 * 8 + 0x10;
  FUN_0041e6a3(DAT_00486870,DAT_00486874,iVar1,DAT_0048687c,1,0x3a);
  FUN_0041e5f6();
  FUN_0047cae3(0);
  return iVar1;
}

