/* Ghidra pseudocode, not original source. Address: 00473c61 */

void __fastcall FUN_00473c61(uint *param_1)

{
  int iVar1;
  
  iVar1 = FUN_0047fc5a((char *)param_1[4]);
  FUN_0040ed36(&DAT_00492f38,4);
  if ((*(byte *)((int)param_1 + 0x15) & 0x40) == 0) {
    FUN_0040ec84(&DAT_00492f38,0x3a);
  }
  else {
    FUN_0040ec84(&DAT_00492f38,0x55);
  }
  FUN_0040ecbc(&DAT_00492f38,0);
  FUN_0047cae3(0);
  FUN_0041e5db();
  FUN_0047d1f1(4,0x12,0);
  FUN_0047dbc3(*param_1,param_1[1],*param_1 + param_1[2],param_1[1] + 0x13,0);
  FUN_0047d1f1(0,0x18,0);
  FUN_0047dbc3(*param_1 + 2,param_1[1] + 2,*param_1 + param_1[2],param_1[1] + 0x13,0);
  FUN_0047d1f1(4,0x15,0);
  FUN_0047dbc3(*param_1 + 2,param_1[1] + 2,(*param_1 - 2) + param_1[2],param_1[1] + 0x11,0);
  FUN_0047d1f1(4,0x1f,0);
  MoveToXY(&DAT_00492f38,(*param_1 >> 3) + 1,param_1[1] + 2);
  if (((*(byte *)((int)param_1 + 0x15) & 3) < 2) && (param_1[4] != 0)) {
    MoveToXY(&DAT_00492f38,(*param_1 >> 3) + ((param_1[2] >> 3) - iVar1 >> 1),param_1[1] + 2);
    FUN_0040faa0();
  }
  FUN_0041e5f6();
  return;
}

