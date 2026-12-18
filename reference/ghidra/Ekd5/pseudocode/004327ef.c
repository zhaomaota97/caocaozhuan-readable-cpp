/* Ghidra pseudocode, not original source. Address: 004327ef */

void __thiscall FUN_004327ef(void *this,ushort *param_1,int param_2,int param_3,int param_4)

{
  char cVar1;
  ushort uVar2;
  char *pcVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte *pbVar6;
  byte bVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint local_8;
  
  if (*(int *)((int)this + 0x68) != 0) {
    FUN_0047d1f1(4,0x1f,0);
    pcVar3 = (char *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_0047e251(0,0x168,0x280,0x50,pcVar3);
    for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
      uVar10 = 0xc800;
      puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x20800,0,4);
      puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_0047fcfd(puVar5,puVar4,uVar10);
      bVar7 = (byte)local_8;
      iVar9 = 0x50;
      iVar8 = 0x280;
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x20800,0,4);
      FUN_00430480(pbVar6,iVar8,iVar9,bVar7);
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x20800,0,4);
      FUN_0047e09b((byte *)0x0,(HGLOBAL)0x168,0x280,0x50,pbVar6);
      FUN_00403340(&DAT_004b1b18,2);
      FUN_0042c4e0();
    }
    pcVar3 = (char *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_0047e251(0,0x168,0x280,0x50,pcVar3);
    *(undefined4 *)((int)this + 0x68) = 0;
  }
  if (param_3 != 0) {
    *(undefined4 *)((int)this + 0x60) = 8;
    *(int *)((int)this + 100) = *(int *)((int)this + 100) + 0x18;
  }
  if ((param_2 == 0) || ((param_3 != 0 && (0x1b7 < *(uint *)((int)this + 100))))) {
    *(undefined4 *)((int)this + 0x60) = 8;
    *(undefined4 *)((int)this + 100) = 0x170;
    pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_0047e09b((byte *)0x0,(HGLOBAL)0x168,0x280,0x50,pbVar6);
  }
  FUN_0040ed36(&DAT_00492f38,4);
  FUN_0040ed0a(&DAT_00492f38,0);
  FUN_0040ec84(&DAT_00492f38,0x12);
  FUN_0040ecbc(&DAT_00492f38,0);
  while ((char)*param_1 != '\0') {
    iVar8 = FUN_0042c8b0(*(uint *)((int)this + 0x60),*(int *)((int)this + 100),param_1,1);
    param_1 = (ushort *)((int)param_1 + iVar8);
    *(int *)((int)this + 0x60) = *(int *)((int)this + 0x60) + iVar8;
    if ((char)*param_1 != '\0') {
      *(undefined4 *)((int)this + 0x60) = 8;
      *(int *)((int)this + 100) = *(int *)((int)this + 100) + 0x18;
    }
  }
  FUN_00426066(0x497fb0);
  if (param_4 != 0) {
    uVar2 = FUN_0042a910((undefined2 *)&DAT_004b0770);
    if ((uVar2 & 0x800) == 0) {
      cVar1 = FUN_0041c330(0x4b0770);
      if (cVar1 == '\0') {
        FUN_0042c646(5);
      }
      else if (cVar1 == '\x01') {
        FUN_0042c646(10);
      }
      else {
        FUN_0042c646(0x14);
      }
    }
    else {
      FUN_0042c733();
    }
  }
  FUN_00426066(0x497fb0);
  return;
}

