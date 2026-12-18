/* Ghidra pseudocode, not original source. Address: 0042de12 */

uint __cdecl FUN_0042de12(ushort *param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  undefined1 *puVar3;
  int iVar4;
  char *pcVar5;
  byte *pbVar6;
  byte *pbVar7;
  byte *pbVar8;
  HGLOBAL pvVar9;
  undefined4 uVar10;
  byte bVar11;
  byte bVar12;
  uint local_4c;
  uint local_40;
  int local_38;
  ushort *local_20;
  HGLOBAL local_1c [3];
  uint local_10;
  byte *local_c;
  int local_8;
  
  uVar1 = FUN_00455e6b(0x4b4250);
  local_10 = FUN_00455e44(0x4b4250);
  uVar2 = local_10 >> 1;
  uVar1 = uVar1 >> 1;
  FUN_0042c557();
  FUN_0040ed36(&DAT_00492f38,4);
  FUN_0040ecbc(&DAT_00492f38,0);
  FUN_0041e5db();
  FUN_004735bb(&DAT_004b6930,(byte *)(uVar2 - 0xd8),(HGLOBAL)(uVar1 - 0x30),0x1b0,0x60,1);
  FUN_0041e5f6();
  FUN_0047d1f1(4,0x1f,0);
  puVar3 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0xb100,0,4);
  iVar4 = FUN_004075a7((ushort *)(&DAT_004a1b68 + param_2 * 0x48));
  FUN_0041fc89(&DAT_004ac538,iVar4,puVar3);
  pcVar5 = (char *)FUN_0047fa40(&DAT_004ae4c8,0xc500,0,4);
  FUN_0047e251(uVar2 - 0xd0,uVar1 - 0x28,0x40,0x50,pcVar5);
  for (local_4c = 0xf; local_4c != 0; local_4c = local_4c + -1) {
    FUN_0041e5db();
    bVar12 = 0;
    puVar3 = (undefined1 *)0x0;
    iVar4 = 1;
    bVar11 = (byte)local_4c;
    pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0xd900,0,4);
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0xc500,0,4);
    pbVar8 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0xb100,0,4);
    FUN_0042fd5a(0x40,0x50,pbVar8,pbVar7,pbVar6,bVar11,iVar4,puVar3,bVar12);
    pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0xd900,0,4);
    FUN_0047e09b((byte *)(uVar2 - 0xd0),(HGLOBAL)(uVar1 - 0x28),0x40,0x50,pbVar6);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,1);
    FUN_0042c4e0();
  }
  FUN_0047d1f1(4,0x1f,0);
  FUN_0041e5db();
  FUN_0041e6a3(uVar2 - 0x68,uVar1 - 0x16,0x120,0x40,0,0x12);
  FUN_0047d1f1(4,0x1f,0);
  pbVar6 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x198c0,0,4);
  FUN_0047e09b((byte *)(uVar2 - 0x88),(HGLOBAL)(uVar1 + 0xc),0x10,0x10,pbVar6);
  pbVar6 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x19ac0,0,4);
  FUN_0047e09b((byte *)(uVar2 - 0x78),(HGLOBAL)(uVar1 - 0x16),0x10,0x40,pbVar6);
  pbVar6 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x19ec0,0,4);
  FUN_0047e09b((byte *)(uVar2 + 0xb8),(HGLOBAL)(uVar1 - 0x16),0x10,0x40,pbVar6);
  local_20 = param_1;
  local_c = (byte *)((int)((uVar2 - 0x68) + ((int)(uVar2 - 0x68) >> 0x1f & 7U)) >> 3);
  _memset(local_1c,0xffff,3);
  local_38 = 0x1e;
  SendMessageA(DAT_004b6a68,0x202,0,0);
  FUN_0040ec84(&DAT_00492f38,0x1f);
  for (bVar11 = 0; ((char)*local_20 != '\0' && (bVar11 < 3)); bVar11 = bVar11 + 1) {
    if (bVar11 != 0) {
      FUN_0041e5db();
    }
    iVar4 = FUN_0042c8b0((int)((uVar2 - 0x68) + ((int)(uVar2 - 0x68) >> 0x1f & 7U)) >> 3,
                         (int)(uVar1 - 0x30) + local_38,local_20,0);
    local_20 = (ushort *)((int)local_20 + iVar4);
    local_1c[bVar11] = (HGLOBAL)((uVar1 - 0x31) + local_38);
    local_38 = local_38 + 0x14;
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,10);
    FUN_0042c4e0();
  }
  FUN_00426066(0x497fb0);
  SendMessageA(DAT_004b6a68,0x202,0,0);
  local_c = (byte *)((int)local_c << 3);
  local_8 = 0x1440;
  pcVar5 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
  FUN_0047e251((int)local_c,(int)local_1c[0],0x120,0x40,pcVar5);
  for (local_4c = 0; local_4c < bVar11; local_4c = local_4c + 1) {
    pcVar5 = (char *)FUN_0047fa40(&DAT_004ae4c8,local_4c * local_8,0,4);
    FUN_0047e251((int)local_c,(int)local_1c[local_4c],0x120,0x12,pcVar5);
    iVar4 = 0;
    uVar2 = 0x12;
    uVar1 = 0x120;
    pcVar5 = (char *)FUN_0047fa40(&DAT_004ae4c8,local_4c * local_8,0,4);
    FUN_0042e42b(pcVar5,uVar1,uVar2,iVar4);
  }
  FUN_0047d1f1(4,0x1f,0);
  do {
    FUN_0047eac4();
    pbVar6 = (byte *)FUN_00425c26(0x497fb0);
    pvVar9 = (HGLOBAL)FUN_00425c37(0x497fb0);
    local_40 = 0xff;
    FUN_0041e5db();
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
    FUN_0047e09b(local_c,local_1c[0],0x120,0x40,pbVar7);
    if ((local_c <= pbVar6) && (pbVar6 < local_c + 0x120)) {
      for (local_4c = 0; local_4c < bVar11; local_4c = local_4c + 1) {
        if ((local_1c[local_4c] <= pvVar9) && (pvVar9 < (HGLOBAL)((int)local_1c[local_4c] + 0x12U)))
        {
          pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,local_4c * local_8,0,4);
          FUN_0047e09b(local_c,local_1c[local_4c],0x120,0x12,pbVar6);
          local_40 = local_4c & 0xff;
          break;
        }
      }
    }
    FUN_0041e5f6();
    if ((local_40 != 0xff) && (iVar4 = FUN_0042c56b(), iVar4 == 1)) {
      iVar4 = 1;
      uVar2 = 0x12;
      uVar1 = 0x120;
      pcVar5 = (char *)FUN_0047fa40(&DAT_004ae4c8,local_40 * local_8,0,4);
      FUN_0042e42b(pcVar5,uVar1,uVar2,iVar4);
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,local_40 * local_8,0,4);
      FUN_0047e09b(local_c,local_1c[local_40],0x120,0x12,pbVar6);
      FUN_00403340(&DAT_004b1b18,2);
      FUN_0042c4e0();
      FUN_00426066(0x497fb0);
      uVar10 = FUN_00473623(0x4b6930);
      return CONCAT31((int3)((uint)uVar10 >> 8),(undefined1)local_40);
    }
  } while( true );
}

