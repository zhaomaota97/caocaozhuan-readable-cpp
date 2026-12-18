/* Ghidra pseudocode, not original source. Address: 00431e13 */

void __cdecl FUN_00431e13(uint param_1)

{
  bool bVar1;
  bool bVar2;
  char *pcVar3;
  int iVar4;
  undefined3 extraout_var;
  byte *pbVar5;
  undefined4 *puVar6;
  ushort *puVar7;
  byte bVar8;
  byte bVar9;
  undefined1 *puVar10;
  int iVar11;
  uint uVar12;
  byte *local_10;
  
  bVar1 = false;
  if (param_1 < 0x1a) {
    puVar7 = (ushort *)(&DAT_004a1b68 + *(int *)(&DAT_004b2b30 + param_1 * 4) * 0x48);
    pcVar3 = (char *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_0047e251(0,0,0xd0,0x1b8,pcVar3);
    puVar10 = &DAT_004ad0a8;
    iVar4 = FUN_004075a7(puVar7);
    FUN_0041fc89(&DAT_004ac538,iVar4,puVar10);
    bVar2 = FUN_0041a190(*(int *)(&DAT_004b2b30 + param_1 * 4));
    if (CONCAT31(extraout_var,bVar2) == 0) {
      if (*(int *)(&DAT_004b2b30 + param_1 * 4) == 3) {
        FUN_0047fd13((undefined4 *)&DAT_004ad0a8,0x1400,0x1f);
        bVar1 = true;
      }
      else {
        FUN_0043087a(&DAT_004ad0a8,0x40,0x50);
      }
    }
    for (local_10 = (byte *)0xffffffb8; (int)local_10 < 0x11; local_10 = local_10 + 8) {
      FUN_0041e5db();
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4100,0,4);
      FUN_0047e09b((byte *)0x0,(HGLOBAL)0x50,0xd0,0x50,pbVar5);
      FUN_0047e09b(local_10,(HGLOBAL)0x50,0x40,0x50,&DAT_004ad0a8);
      FUN_0041e5f6();
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
    }
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ed0a(&DAT_00492f38,0);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0040ecf4(&DAT_00492f38,0x2a);
    FUN_0040ecbc(&DAT_00492f38,0);
    if (bVar1) {
      iVar11 = 0xb0;
      iVar4 = FUN_0047fc5a(&DAT_0048c850);
      MoveToXY(&DAT_00492f38,(8U - iVar4 >> 1) + 2,iVar11);
      FUN_0040faa0();
    }
    else {
      iVar11 = 0xb0;
      pcVar3 = (char *)FUN_00407757((int)puVar7);
      iVar4 = FUN_0047fc5a(pcVar3);
      MoveToXY(&DAT_00492f38,(8U - iVar4 >> 1) + 2,iVar11);
      FUN_00407757((int)puVar7);
      FUN_0040faa0();
    }
    FUN_00403340(&DAT_004b1b18,0x14);
    FUN_0042c4e0();
    FUN_0041e5db();
    MoveToXY(&DAT_00492f38,2,0xd8);
    FUN_0040ed0a(&DAT_00492f38,1);
    FUN_0040ecf4(&DAT_00492f38,0x3a);
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,2,0xf8);
    FUN_0040ed0a(&DAT_00492f38,0);
    if (bVar1) {
      FUN_0040faa0();
    }
    else {
      FUN_004327c0((int)puVar7);
      FUN_004327a0((int)puVar7);
      FUN_0040faa0();
    }
    MoveToXY(&DAT_00492f38,2,0x120);
    FUN_0040ed0a(&DAT_00492f38,1);
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,2,0x140);
    FUN_0040ed0a(&DAT_00492f38,0);
    if (bVar1) {
      FUN_0040faa0();
    }
    else {
      FUN_004065d0((int)puVar7);
      FUN_0040faa0();
    }
    MoveToXY(&DAT_00492f38,2,0x168);
    FUN_0040ed0a(&DAT_00492f38,1);
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,2,0x188);
    FUN_0040ed0a(&DAT_00492f38,0);
    if (bVar1) {
      FUN_0040faa0();
    }
    else {
      FUN_00406610((int)puVar7);
      FUN_0040faa0();
    }
    FUN_0041e5f6();
    if (param_1 == 0x19) {
      FUN_00403340(&DAT_004b1b18,0x78);
    }
    else {
      FUN_00403340(&DAT_004b1b18,100);
    }
    FUN_0042c4e0();
    FUN_0041e5db();
    pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,0xd0,0x1b8,pbVar5);
    FUN_0047e251(0x10,0x50,0x40,0x50,&DAT_004aab98);
    FUN_0047e09b((byte *)0x10,(HGLOBAL)0x50,0x40,0x50,&DAT_004ad0a8);
    FUN_0041e5f6();
    for (local_10 = (byte *)0x0; (int)local_10 < 0x10; local_10 = (byte *)((int)local_10 + 1)) {
      FUN_0041e5db();
      uVar12 = 0x1400;
      puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x16580,0,4);
      FUN_0047fcfd((undefined4 *)&DAT_004ad0a8,puVar6,uVar12);
      bVar9 = 0;
      puVar10 = (undefined1 *)0x0;
      iVar4 = 0;
      bVar8 = (byte)local_10;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x16580,0,4);
      FUN_0042fd5a(0x40,0x50,&DAT_004ad0a8,&DAT_004aab98,pbVar5,bVar8,iVar4,puVar10,bVar9);
      FUN_0047e09b((byte *)0x10,(HGLOBAL)0x50,0x40,0x50,&DAT_004aab98);
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x16580,0,4);
      FUN_0047e09b((byte *)0x10,(HGLOBAL)0x50,0x40,0x50,pbVar5);
      FUN_0041e5f6();
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
    }
    FUN_0047e09b((byte *)0x10,(HGLOBAL)0x50,0x40,0x50,&DAT_004aab98);
  }
  return;
}

