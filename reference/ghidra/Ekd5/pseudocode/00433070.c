/* Ghidra pseudocode, not original source. Address: 00433070 */

void __thiscall FUN_00433070(void *this,int param_1)

{
  byte bVar1;
  undefined4 *puVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  undefined4 extraout_EDX;
  byte bVar6;
  int iVar7;
  undefined1 *puVar8;
  byte bVar9;
  uint local_c;
  
  bVar1 = FUN_00432aa1(this,param_1);
  if (bVar1 != 0xff) {
    puVar2 = (undefined4 *)((int)this + (uint)bVar1 * 0xc);
    for (local_c = 0; local_c < 0x10; local_c = local_c + 1) {
      FUN_0041e5db();
      bVar9 = 0;
      puVar8 = (undefined1 *)0x0;
      iVar7 = 1;
      bVar6 = (byte)local_c;
      pbVar3 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x20800,0,4);
      pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,*(uint *)(&DAT_0048c950 + (uint)bVar1 * 4),0,4);
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,*(uint *)(&DAT_0048c930 + (uint)bVar1 * 4),0,4);
      FUN_0042fd5a(0x40,0x50,pbVar5,pbVar4,pbVar3,bVar6,iVar7,puVar8,bVar9);
      pbVar3 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x20800,0,4);
      FUN_0047e09b((byte *)puVar2[1],(HGLOBAL)puVar2[2],0x40,0x50,pbVar3);
      FUN_0041e5f6();
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
    }
    FUN_0041e5db();
    FUN_00432e21(this,CONCAT31((int3)((uint)extraout_EDX >> 8),bVar1));
    FUN_0041e5f6();
    *puVar2 = 0xffff;
    puVar2[1] = 0;
    puVar2[2] = 0;
  }
  return;
}

