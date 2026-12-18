/* Ghidra pseudocode, not original source. Address: 0044a436 */

void __fastcall FUN_0044a436(int param_1)

{
  char cVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  byte *pbVar5;
  int iVar6;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar7;
  int iVar8;
  uint local_c;
  int local_8;
  
  FUN_0047cae3(3);
  FUN_0047d1ca(7);
  for (local_8 = 0; local_8 < 0x73; local_8 = local_8 + 1) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + local_8 * 0x24));
    if (cVar1 == '\x02') {
      uVar3 = FUN_0043fc1a((uint)(&DAT_004b2c50 + local_8 * 0x24));
      switch(uVar3 & 0xff) {
      case 0:
        local_c = 0x2a;
        break;
      case 1:
        local_c = 0xad;
        break;
      case 2:
        local_c = 0xac;
        break;
      case 3:
        local_c = 0xac;
        break;
      default:
        local_c = 0xac;
      }
      FUN_0047d1f1(4,local_c,0);
      iVar8 = 0;
      iVar4 = FUN_00403360((int)(&DAT_004b2c50 + local_8 * 0x24));
      iVar4 = (*(byte *)(iVar4 + 1) + 1) * 6 + -2 + (uint)*(byte *)(param_1 + 0x509);
      pbVar5 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + local_8 * 0x24));
      iVar7 = (*pbVar5 + 1) * 6 + -2 + (uint)*(byte *)(param_1 + 0x508);
      iVar6 = FUN_00403360((int)(&DAT_004b2c50 + local_8 * 0x24));
      iVar6 = (uint)*(byte *)(iVar6 + 1) * 6 + (uint)*(byte *)(param_1 + 0x509);
      pbVar5 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + local_8 * 0x24));
      FUN_0047dbc3((uint)*pbVar5 * 6 + (uint)*(byte *)(param_1 + 0x508),iVar6,iVar7,iVar4,iVar8);
      if (((local_c == 0x2a) &&
          (bVar2 = FUN_00425af0(&DAT_004b2c50 + local_8 * 0x24,2), CONCAT31(extraout_var,bVar2) != 0
          )) && (bVar2 = FUN_00425af0(&DAT_004b2c50 + local_8 * 0x24,4),
                CONCAT31(extraout_var_00,bVar2) != 0)) {
        FUN_0047d1f1(4,0x2e,0);
        iVar8 = 0;
        iVar4 = FUN_00403360((int)(&DAT_004b2c50 + local_8 * 0x24));
        iVar4 = (*(byte *)(iVar4 + 1) + 1) * 6 + -3 + (uint)*(byte *)(param_1 + 0x509);
        pbVar5 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + local_8 * 0x24));
        iVar7 = (*pbVar5 + 1) * 6 + -3 + (uint)*(byte *)(param_1 + 0x508);
        iVar6 = FUN_00403360((int)(&DAT_004b2c50 + local_8 * 0x24));
        iVar6 = (uint)*(byte *)(iVar6 + 1) * 6 + 1 + (uint)*(byte *)(param_1 + 0x509);
        pbVar5 = (byte *)FUN_00403360((int)(&DAT_004b2c50 + local_8 * 0x24));
        FUN_0047dbc3((uint)*pbVar5 * 6 + 1 + (uint)*(byte *)(param_1 + 0x508),iVar6,iVar7,iVar4,
                     iVar8);
      }
    }
  }
  FUN_0047d1f1(4,0x1f,0);
  FUN_0047cae3(0);
  return;
}

