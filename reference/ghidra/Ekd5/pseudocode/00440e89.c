/* Ghidra pseudocode, not original source. Address: 00440e89 */

void __cdecl
FUN_00440e89(int param_1,int param_2,undefined4 param_3,int param_4,char param_5,byte param_6)

{
  bool bVar1;
  byte bVar2;
  int iVar3;
  undefined3 extraout_var;
  int iVar4;
  
  if (param_5 == '\x01') {
    MoveToXY(&DAT_00492f38,param_1 + 1,param_2);
    FUN_0040ec84(&DAT_00492f38,0x24);
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,param_1 + 6,param_2);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,param_1 + 0xc,param_2);
    FUN_0040ec84(&DAT_00492f38,0x43);
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,param_1 + 0x11,param_2);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0040faa0();
  }
  else if (param_5 == '\x02') {
    MoveToXY(&DAT_00492f38,param_1 + 1,param_2);
    FUN_0040ec84(&DAT_00492f38,0x24);
    iVar3 = FUN_00449bac(param_6);
    if ((iVar3 == 0) && (bVar1 = FUN_00449c36(param_6), CONCAT31(extraout_var,bVar1) == 0)) {
      FUN_0043e320((int)(&DAT_004af4c0 + (uint)param_6 * 0x46));
      FUN_0040faa0();
    }
    else {
      FUN_0040faa0();
      MoveToXY(&DAT_00492f38,param_1 + 6,param_2);
      FUN_0040ec84(&DAT_00492f38,0x12);
      FUN_0040faa0();
    }
    MoveToXY(&DAT_00492f38,param_1 + 0xc,param_2);
    FUN_0040ec84(&DAT_00492f38,0x43);
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,param_1 + 0x11,param_2);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0040faa0();
  }
  else if (param_5 == '\x03') {
    bVar2 = FUN_0043e320((int)(&DAT_004af4c0 + (uint)param_6 * 0x46));
    MoveToXY(&DAT_00492f38,param_1 + 1,param_2);
    FUN_0040ec84(&DAT_00492f38,0x35);
    switch(bVar2) {
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0x15:
    case 0x16:
    case 0x1b:
      FUN_0040faa0();
      break;
    case 0x13:
    case 0x14:
      FUN_0040faa0();
      iVar3 = param_2;
      iVar4 = FUN_0047fc5a((&PTR_DAT_0048bd40)[bVar2]);
      MoveToXY(&DAT_00492f38,param_1 + 2 + iVar4,iVar3);
      FUN_0040ec84(&DAT_00492f38,0x12);
      FUN_0040faa0();
    }
    MoveToXY(&DAT_00492f38,param_1 + 0xc,param_2);
    FUN_0040ec84(&DAT_00492f38,0x43);
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,param_1 + 0x11,param_2);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0040faa0();
  }
  else if (param_5 == '\x04') {
    bVar2 = FUN_00409540((int)(&DAT_004a1140 + (uint)param_6 * 0x19));
    MoveToXY(&DAT_00492f38,param_1 + 1,param_2);
    FUN_0040ec84(&DAT_00492f38,0x35);
    FUN_0040faa0();
    switch(bVar2) {
    case 0x3f:
    case 0x40:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4a:
      iVar3 = FUN_0047fc5a(*(char **)(s_WEATHER_E5_0048bc00 + (uint)bVar2 * 4 + 8));
      MoveToXY(&DAT_00492f38,param_1 + 2 + iVar3,param_2);
      FUN_0040ec84(&DAT_00492f38,0x12);
      FUN_0040faa0();
      break;
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x4c:
      iVar3 = FUN_0047fc5a(*(char **)(s_WEATHER_E5_0048bc00 + (uint)bVar2 * 4 + 8));
      MoveToXY(&DAT_00492f38,param_1 + 2 + iVar3,param_2);
      FUN_0040ec84(&DAT_00492f38,0x12);
      FUN_0040faa0();
      break;
    case 0x4b:
      iVar3 = FUN_0047fc5a(*(char **)(s_WEATHER_E5_0048bc00 + (uint)bVar2 * 4 + 8));
      MoveToXY(&DAT_00492f38,param_1 + 2 + iVar3,param_2);
      FUN_0040ec84(&DAT_00492f38,0x12);
      FUN_0040faa0();
    }
  }
  return;
}

