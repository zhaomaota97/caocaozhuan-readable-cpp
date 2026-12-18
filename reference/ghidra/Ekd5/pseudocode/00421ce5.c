/* Ghidra pseudocode, not original source. Address: 00421ce5 */

void __fastcall FUN_00421ce5(void *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  int iVar4;
  undefined3 extraout_var;
  undefined4 extraout_ECX;
  byte bVar5;
  undefined4 uVar6;
  undefined1 local_10;
  
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    *(byte *)((int)param_1 + 0x254) = (&switchD_00421d54::switchdataD_00486708)[bVar1];
    if ((&switchD_00421d54::switchdataD_00486708)[bVar1] - 0x40 < 0x70) {
      switch(bVar1) {
      case 0:
        local_10 = 8;
        break;
      case 1:
        local_10 = 0x19;
        break;
      case 2:
        local_10 = 0x1a;
        break;
      case 3:
        local_10 = 0x1b;
        break;
      case 4:
        local_10 = 0x17;
        break;
      case 5:
        local_10 = 0x21;
        break;
      case 6:
        local_10 = 0x11;
        break;
      case 7:
        local_10 = 10;
      }
    }
    uVar6 = 0x44c00;
    iVar4 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_004014f8(&DAT_004917b0,(uint *)s_MEFF_E5_0048bbf8,
                 CONCAT31((int3)((uint)extraout_ECX >> 8),local_10),iVar4,uVar6);
    bVar5 = 0;
    cVar3 = '\0';
    while ((bVar5 < 0x74 && (*(char *)((int)param_1 + bVar5 + 0xd) != -1))) {
      if (*(byte *)((int)param_1 + bVar5 + 0x255) ==
          (&switchD_00421d54::switchdataD_00486708)[bVar1]) {
        uVar2 = FUN_00401e3c(&DAT_004917b0);
        if (CONCAT31(extraout_var,uVar2) != 0) {
          cVar3 = cVar3 + '\x01';
        }
      }
      bVar5 = bVar5 + 1;
    }
    if (cVar3 != '\0') {
      FUN_00401e5c(&DAT_004917b0,param_1);
    }
    FUN_004016ab(&DAT_004917b0);
  }
  return;
}

