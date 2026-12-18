/* Ghidra pseudocode, not original source. Address: 0045daf5 */

void __fastcall FUN_0045daf5(void *param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  uint local_14;
  
  FUN_0047cae3(7);
  for (local_14 = 0; local_14 < *(uint *)((int)param_1 + 4); local_14 = local_14 + 1) {
    pcVar1 = (char *)FUN_0047fa40((void *)((int)param_1 + 0x4c),local_14 * 0xe00,0,4);
    iVar2 = FUN_0045d3a2(param_1,(uint)*(byte *)((int)param_1 + local_14 + 10));
    iVar3 = FUN_0045d3cc(param_1,(uint)*(byte *)((int)param_1 + local_14 + 10));
    FUN_0047e251(iVar2,iVar3,0x38,0x40,pcVar1);
  }
  pbVar4 = (byte *)FUN_0047fa40((void *)((int)param_1 + 0x74),0,0,4);
  for (local_14 = 0; local_14 < 2; local_14 = local_14 + 1) {
    FUN_0047e251(*(int *)(&DAT_00486798 + local_14 * 0x10) + 2,
                 *(int *)(&DAT_0048679c + local_14 * 0x10) + 4,0x58,0x10,(char *)pbVar4);
    FUN_004306aa(pbVar4,0x58,0x10,0,0x70,0xf0,0x3d,0);
    FUN_0047e09b((byte *)(*(int *)(&DAT_00486798 + local_14 * 0x10) + 2),
                 (HGLOBAL)(*(int *)(&DAT_0048679c + local_14 * 0x10) + 4),0x58,0x10,pbVar4);
  }
  FUN_0047e251(300,0xf4,0x5a,0x2a,(char *)pbVar4);
  FUN_0047cae3(8);
  for (local_14 = 0; local_14 < 0xf; local_14 = local_14 + 1) {
    iVar2 = FUN_0045d3f4(local_14);
    iVar3 = FUN_0045d415(local_14);
    pcVar1 = (char *)FUN_0047fa40((void *)((int)param_1 + 0x60),local_14 * 0x900,0,4);
    FUN_0047e251(iVar2,iVar3,0x30,0x30,pcVar1);
  }
  FUN_0047cae3(0);
  return;
}

