/* Ghidra pseudocode, not original source. Address: 0042097a */

bool __cdecl FUN_0042097a(undefined1 param_1,uint param_2)

{
  undefined1 uVar1;
  byte bVar2;
  byte *pbVar3;
  int iVar4;
  bool bVar5;
  
  bVar5 = true;
  switch(param_1) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
    pbVar3 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24));
    uVar1 = FUN_00435991(pbVar3);
    iVar4 = FUN_00420ab6(uVar1);
    bVar5 = iVar4 != 0;
    break;
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
    pbVar3 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24));
    bVar2 = FUN_00435991(pbVar3);
    iVar4 = FUN_00420b17(bVar2);
    bVar5 = iVar4 != 0;
    break;
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
    pbVar3 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24));
    uVar1 = FUN_00435991(pbVar3);
    iVar4 = FUN_00420b42(uVar1);
    bVar5 = iVar4 != 0;
    break;
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
    pbVar3 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24));
    bVar2 = FUN_00435991(pbVar3);
    iVar4 = FUN_00420b98(bVar2);
    if (iVar4 == 0) {
      bVar5 = false;
    }
  }
  return bVar5;
}

