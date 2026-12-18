/* Ghidra pseudocode, not original source. Address: 00473e33 */

undefined1 __fastcall FUN_00473e33(uint *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  byte *pbVar5;
  undefined1 local_10;
  
  FUN_00425bc2(&DAT_00497fb0);
  iVar1 = FUN_00425c26(0x497fb0);
  iVar2 = FUN_00425c37(0x497fb0);
  local_10 = 0xff;
  *(undefined1 *)((int)param_1 + 0x16) = 0;
  iVar3 = FUN_00425c0d(&DAT_00497fb0);
  if (((iVar3 == 1) && ((*(byte *)((int)param_1 + 0x15) & 0x40) == 0)) &&
     (((*(byte *)((int)param_1 + 0x15) & 0x80) != 0 ||
      (((((int)*param_1 <= iVar1 && ((int)param_1[1] <= iVar2)) &&
        (iVar1 < (int)(*param_1 + param_1[2]))) && (iVar2 < (int)(param_1[1] + param_1[3]))))))) {
    FUN_00426066(0x497fb0);
    FUN_0047467a(&DAT_004b69b0,0,1);
    FUN_0041e5db();
    pcVar4 = (char *)FUN_0040e090(&DAT_004af490);
    FUN_0047e251(*param_1 + 8,param_1[1] + 2,param_1[2] - 0x10,0x10,pcVar4);
    FUN_0047d1f1(4,0x18,0);
    FUN_0047dbc3(*param_1,param_1[1],*param_1 + param_1[2],param_1[1] + 0x13,0);
    FUN_0047d1f1(0,0x12,0);
    FUN_0047dbc3(*param_1 + 2,param_1[1] + 2,*param_1 + param_1[2],param_1[1] + 0x13,0);
    FUN_0047d1f1(4,0x15,0);
    FUN_0047dbc3(*param_1 + 2,param_1[1] + 2,(*param_1 - 2) + param_1[2],param_1[1] + 0x11,0);
    FUN_0047d1f1(4,0x1f,0);
    pbVar5 = (byte *)FUN_0040e090(&DAT_004af490);
    FUN_0047e09b((byte *)(*param_1 + 8),(HGLOBAL)(param_1[1] + 2),param_1[2] - 0x10,0x10,pbVar5);
    FUN_0041e5f6();
    FUN_0042c600();
    FUN_00425bc2(&DAT_00497fb0);
    iVar1 = FUN_00425c26(0x497fb0);
    iVar2 = FUN_00425c37(0x497fb0);
    FUN_0042c4cb(2);
    FUN_0042c4e0();
    FUN_00473c61(param_1);
    if (((iVar1 < (int)*param_1) || (iVar2 < (int)param_1[1])) ||
       (((int)(*param_1 + param_1[2]) <= iVar1 || ((int)(param_1[1] + param_1[3]) <= iVar2)))) {
      FUN_00426066(0x497fb0);
      *(undefined1 *)((int)param_1 + 0x16) = 1;
    }
    else {
      local_10 = (undefined1)param_1[5];
    }
  }
  return local_10;
}

