/* Ghidra pseudocode, not original source. Address: 00432ed9 */

void __fastcall FUN_00432ed9(void *param_1,undefined4 param_2,byte param_3,int param_4,int param_5)

{
  undefined1 *puVar1;
  int iVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  int *piVar6;
  byte bVar7;
  byte bVar8;
  int local_c;
  
  piVar6 = (int *)((int)param_1 + (uint)param_3 * 0xc);
  if (param_4 != 0) {
    FUN_00432e7d(param_1,CONCAT31((int3)((uint)param_2 >> 8),param_3));
    puVar1 = (undefined1 *)
             FUN_0047fa40(&DAT_004ae4c8,*(uint *)(&DAT_0048c930 + (uint)param_3 * 4),0,4);
    iVar2 = FUN_004075a7((ushort *)(&DAT_004a1b68 + *piVar6 * 0x48));
    FUN_0041fc89(&DAT_004ac538,iVar2,puVar1);
    if (param_5 != 0) {
      for (local_c = 0xf; local_c != 0; local_c = local_c + -1) {
        FUN_0041e5db();
        bVar8 = 0;
        puVar1 = (undefined1 *)0x0;
        iVar2 = 1;
        bVar7 = (byte)local_c;
        pbVar3 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x20800,0,4);
        pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,*(uint *)(&DAT_0048c950 + (uint)param_3 * 4),0,4
                                     );
        pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,*(uint *)(&DAT_0048c930 + (uint)param_3 * 4),0,4
                                     );
        FUN_0042fd5a(0x40,0x50,pbVar5,pbVar4,pbVar3,bVar7,iVar2,puVar1,bVar8);
        pbVar3 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x20800,0,4);
        FUN_0047e09b((byte *)piVar6[1],(HGLOBAL)piVar6[2],0x40,0x50,pbVar3);
        FUN_0041e5f6();
        FUN_00403340(&DAT_004b1b18,1);
        FUN_0042c4e0();
      }
    }
  }
  FUN_0041e5db();
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004ae4c8,*(uint *)(&DAT_0048c930 + (uint)param_3 * 4),0,4);
  FUN_0047e09b((byte *)piVar6[1],(HGLOBAL)piVar6[2],0x40,0x50,pbVar3);
  FUN_0041e5f6();
  return;
}

