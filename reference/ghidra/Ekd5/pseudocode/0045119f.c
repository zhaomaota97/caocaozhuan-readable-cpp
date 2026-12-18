/* Ghidra pseudocode, not original source. Address: 0045119f */

void __cdecl FUN_0045119f(int param_1,uint param_2,int param_3,void *param_4,uint param_5)

{
  byte *pbVar1;
  uint uVar2;
  uint uVar3;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  uVar3 = param_3 * 8 + 0x40U >> 3;
  uVar2 = *(uint *)(&DAT_0048e240 + param_1 * 4);
  FUN_0041e5db();
  FUN_0041e6a3(param_2,uVar3,0x80,8,0,0x1f);
  pbVar1 = (byte *)FUN_0047fa40(&DAT_004aeb50,uVar2,0,4);
  FUN_0047d38d(8,8,pbVar1);
  uVar2 = FUN_0045111c(param_5,param_1,param_4,param_1,param_5);
  if (uVar2 != 0) {
    FUN_0047dbc3(param_2,uVar3,(param_2 - 1) + uVar2,uVar3 + 7,2);
  }
  FUN_0041e5f6();
  FUN_0040ed36(&DAT_00492f38,4);
  FUN_0040ed0a(&DAT_00492f38,1);
  FUN_0040ecbc(&DAT_00492f38,0);
  FUN_0040ec84(&DAT_00492f38,0x12);
  FUN_0040ecf4(&DAT_00492f38,0x1f);
  if (param_1 == 0) {
    MoveToXY(&DAT_00492f38,(param_2 >> 3) + 3,param_3);
    FUN_0040721b(param_4,extraout_EDX);
    FUN_0040faa0();
  }
  else if (param_1 == 1) {
    MoveToXY(&DAT_00492f38,(param_2 >> 3) + 3,param_3);
    FUN_0040724a(param_4,extraout_EDX_00);
    FUN_0040faa0();
  }
  else if (param_1 == 2) {
    MoveToXY(&DAT_00492f38,(param_2 >> 3) + 3,param_3);
    if ((param_5 & 0xff) == 0xff) {
      FUN_0040faa0();
    }
    else {
      FUN_0040faa0();
    }
  }
  FUN_0040ed0a(&DAT_00492f38,0);
  return;
}

