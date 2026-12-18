/* Ghidra pseudocode, not original source. Address: 0045137c */

void __cdecl
FUN_0045137c(byte *param_1,HGLOBAL param_2,uint param_3,uint param_4,uint param_5,
            undefined4 *param_6)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  byte *pbVar4;
  char *pcVar5;
  undefined4 *puVar6;
  uint uVar7;
  char local_2008 [4096];
  byte local_1008 [4068];
  undefined4 uStackY_24;
  int iVar8;
  int iVar9;
  uint uVar10;
  char cVar11;
  
  FUN_00481160();
  FUN_0047fcfd(param_6,(undefined4 *)local_1008,param_3 * param_4);
  pbVar4 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + (param_5 & 0xff) * 0x24));
  cVar1 = FUN_00435991(pbVar4);
  if ((cVar1 == '\n') || (cVar1 == '\t')) {
    cVar11 = '\0';
    uStackY_24 = 0x451412;
    uVar7 = param_3;
    uVar10 = param_4;
    pcVar5 = (char *)FUN_0047fa40(&DAT_004aeb50,(-(uint)(param_3 != 0x40) & 0xffffdc00) + 0x4bc0,0,4
                                 );
    FUN_00430a07((char *)local_1008,pcVar5,uVar7,uVar10,cVar11);
  }
  else if (cVar1 == '\x02') {
    cVar11 = '\0';
    uStackY_24 = 0x451461;
    uVar7 = param_3;
    uVar10 = param_4;
    pcVar5 = (char *)FUN_0047fa40(&DAT_004aeb50,(-(uint)(param_3 != 0x40) & 0xffffd500) + 0x5bc0,0,4
                                 );
    FUN_00430a07((char *)local_1008,pcVar5,uVar7,uVar10,cVar11);
  }
  else if (cVar1 == '\x01') {
    cVar11 = '\0';
    uStackY_24 = 0x4514b3;
    uVar7 = param_3;
    uVar10 = param_4;
    pcVar5 = (char *)FUN_0047fa40(&DAT_004aeb50,(-(uint)(param_3 != 0x40) & 0xffffce00) + 0x6bc0,0,4
                                 );
    FUN_00430a07((char *)local_1008,pcVar5,uVar7,uVar10,cVar11);
  }
  else if (cVar1 == '\a') {
    cVar11 = '\0';
    uStackY_24 = 0x451502;
    uVar7 = param_3;
    uVar10 = param_4;
    pcVar5 = (char *)FUN_0047fa40(&DAT_004aeb50,(-(uint)(param_3 != 0x40) & 0xffffc700) + 0x7bc0,0,4
                                 );
    FUN_00430a07((char *)local_1008,pcVar5,uVar7,uVar10,cVar11);
  }
  if (cVar1 == '\r') {
    uVar2 = FUN_0043e320((int)(&DAT_004b2c50 + (param_5 & 0xff) * 0x24));
    switch(uVar2) {
    case 0:
      uVar7 = param_3 * param_4;
      pcVar5 = local_2008;
      iVar9 = 4;
      iVar8 = 0;
      bVar3 = FUN_0041c2d0(0x4b3d08);
      puVar6 = (undefined4 *)
               FUN_0047fa40(&DAT_004aeb50,
                            (-(uint)(param_3 != 0x40) & 0xffffbc00) + 0x14dc0 +
                            (bVar3 & 1) * param_3 * param_4,iVar8,iVar9);
      FUN_0047fcfd(puVar6,(undefined4 *)pcVar5,uVar7);
      break;
    case 1:
      pcVar5 = local_2008;
      iVar9 = 4;
      iVar8 = 0;
      bVar3 = FUN_0041c2d0(0x4b3d08);
      iVar8 = FUN_0047fa40(&DAT_004aeb50,
                           (-(uint)(param_3 != 0x40) & 0xffffae00) + 0x16dc0 +
                           (bVar3 & 1) * param_3 * param_4,iVar8,iVar9);
      FUN_0041ee53((ushort)param_3,param_4,iVar8,(int)pcVar5);
      break;
    case 2:
      uVar7 = param_3 * param_4;
      pcVar5 = local_2008;
      iVar9 = 4;
      iVar8 = 0;
      bVar3 = FUN_0041c2d0(0x4b3d08);
      puVar6 = (undefined4 *)
               FUN_0047fa40(&DAT_004aeb50,
                            (-(uint)(param_3 != 0x40) & 0xffffca00) + 0x12dc0 +
                            (bVar3 & 1) * param_3 * param_4,iVar8,iVar9);
      FUN_0047fcfd(puVar6,(undefined4 *)pcVar5,uVar7);
      break;
    case 3:
      uVar7 = param_3 * param_4;
      pcVar5 = local_2008;
      iVar9 = 4;
      iVar8 = 0;
      bVar3 = FUN_0041c2d0(0x4b3d08);
      puVar6 = (undefined4 *)
               FUN_0047fa40(&DAT_004aeb50,
                            (-(uint)(param_3 != 0x40) & 0xffffae00) + 0x16dc0 +
                            (bVar3 & 1) * param_3 * param_4,iVar8,iVar9);
      FUN_0047fcfd(puVar6,(undefined4 *)pcVar5,uVar7);
    }
    FUN_00430a07((char *)local_1008,local_2008,param_3,param_4,'\0');
  }
  uStackY_24 = 0x451739;
  FUN_00451913(param_1,param_2,param_3,param_4,local_1008,4);
  if (cVar1 == '\r') {
    uVar2 = FUN_0043e320((int)(&DAT_004b2c50 + (param_5 & 0xff) * 0x24));
    switch(uVar2) {
    case 0:
      uVar7 = 0x900;
      pbVar4 = local_1008;
      iVar9 = 4;
      iVar8 = 0;
      bVar3 = FUN_0041c2d0(0x4b3d08);
      puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004aeb50,(bVar3 & 1) * 0x900 + 0xd3c0,iVar8,iVar9);
      FUN_0047fcfd(puVar6,(undefined4 *)pbVar4,uVar7);
      break;
    case 1:
      pbVar4 = local_1008;
      iVar9 = 4;
      iVar8 = 0;
      bVar3 = FUN_0041c2d0(0x4b3d08);
      iVar8 = FUN_0047fa40(&DAT_004aeb50,(bVar3 & 1) * 0x900 + 0xe5c0,iVar8,iVar9);
      FUN_0041ee53(0x30,0x30,iVar8,(int)pbVar4);
      break;
    case 2:
      uVar7 = 0x900;
      pbVar4 = local_1008;
      iVar9 = 4;
      iVar8 = 0;
      bVar3 = FUN_0041c2d0(0x4b3d08);
      puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004aeb50,(bVar3 & 1) * 0x900 + 0xc1c0,iVar8,iVar9);
      FUN_0047fcfd(puVar6,(undefined4 *)pbVar4,uVar7);
      break;
    case 3:
      uVar7 = 0x900;
      pbVar4 = local_1008;
      iVar9 = 4;
      iVar8 = 0;
      bVar3 = FUN_0041c2d0(0x4b3d08);
      puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004aeb50,(bVar3 & 1) * 0x900 + 0xe5c0,iVar8,iVar9);
      FUN_0047fcfd(puVar6,(undefined4 *)pbVar4,uVar7);
    }
    uStackY_24 = 0x4518eb;
    FUN_00451913(param_1 + (param_3 - 0x30 >> 1),(HGLOBAL)((int)param_2 + (param_4 - 0x30 >> 1)),
                 0x30,0x30,local_1008,4);
  }
  return;
}

