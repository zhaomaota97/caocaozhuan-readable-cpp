/* Ghidra pseudocode, not original source. Address: 00453c17 */

void __thiscall FUN_00453c17(void *this,byte param_1,byte param_2,byte param_3,byte param_4)

{
  int iVar1;
  HGLOBAL pvVar2;
  char *pcVar3;
  byte *pbVar4;
  byte *pbVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  byte bVar9;
  uint local_c;
  
  *(byte *)((int)this + 0x44) = param_1;
  *(byte *)((int)this + 0x45) = param_2;
  *(byte *)((int)this + 0x46) = param_3;
  *(byte *)((int)this + 0x47) = param_4;
  uVar6 = (uint)param_3 * 0x30;
  iVar1 = (uint)param_4 * 0x30;
  pbVar5 = (byte *)((uint)param_1 * 0x30 + *(int *)((int)this + 0x3c));
  pvVar2 = (HGLOBAL)((uint)param_2 * 0x30 + *(int *)((int)this + 0x40));
  FUN_0041e5db();
  FUN_0047d1f1(4,0x1f,0);
  pcVar3 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
  FUN_0047e251((int)pbVar5,(int)pvVar2,uVar6,iVar1,pcVar3);
  bVar9 = 4;
  uVar7 = uVar6;
  iVar8 = iVar1;
  pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
  FUN_00430480(pbVar4,uVar7,iVar8,bVar9);
  pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
  FUN_0047e09b(pbVar5,pvVar2,uVar6,iVar1,pbVar4);
  for (local_c = 0; local_c < 3; local_c = local_c + 1) {
    FUN_0047d1f1(4,local_c + 0x1d,0);
    FUN_0047d4be((int)pbVar5,(int)pvVar2 + local_c + iVar1 + -3,(int)(pbVar5 + (uVar6 - 1)),
                 (int)pvVar2 + local_c + iVar1 + -3,0xffff);
    FUN_0047d4be((int)(pbVar5 + local_c + (uVar6 - 3)),(int)pvVar2,
                 (int)(pbVar5 + local_c + (uVar6 - 3)),(int)pvVar2 + iVar1 + -1,0xffff);
    if (local_c == 0) {
      FUN_0047d1f1(4,0x18,0);
      FUN_0047d4be((int)pbVar5,(int)pvVar2,(int)(pbVar5 + (uVar6 - 1)),(int)pvVar2,0xffff);
      FUN_0047d4be((int)pbVar5,(int)pvVar2,(int)pbVar5,(int)pvVar2 + iVar1 + -1,0xffff);
    }
  }
  FUN_0041e5f6();
  return;
}

