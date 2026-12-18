/* Ghidra pseudocode, not original source. Address: 00445e14 */

void __thiscall FUN_00445e14(void *this,int param_1,int param_2,int param_3)

{
  int iVar1;
  byte *pbVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte bVar5;
  int iVar6;
  uint uVar7;
  uint local_c;
  uint local_8;
  
  for (local_8 = 0; local_8 < 2; local_8 = local_8 + 1) {
    if (local_8 == 0) {
      iVar1 = FUN_004400a2(*(int **)(param_1 + 4));
      if (iVar1 == 0) {
        FUN_0041e5db();
        FUN_00443aed(this,param_2,1);
        if (param_3 == 0) {
          iVar1 = param_1;
          pbVar2 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
          FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                       (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar2,iVar1);
          FUN_0041e5f6();
          FUN_00403340(&DAT_004b1b18,2);
          FUN_0042c4e0();
        }
        else {
          FUN_0047467a(&DAT_004b69b0,0x21,1);
          for (local_c = 0; local_c < 0xc; local_c = local_c + 1) {
            uVar7 = 0x4000;
            puVar3 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
            puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
            FUN_0047fcfd(puVar4,puVar3,uVar7);
            bVar5 = (byte)local_c;
            iVar6 = 0x80;
            iVar1 = 0x80;
            pbVar2 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
            FUN_004303c0(pbVar2,iVar1,iVar6,bVar5);
            iVar1 = param_1;
            pbVar2 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
            FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                         (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar2,iVar1);
            FUN_0041e5f6();
            FUN_00403340(&DAT_004b1b18,1);
            FUN_0042c4e0();
          }
        }
      }
      else {
        FUN_0041e5db();
        FUN_00443aed(this,param_2,1);
        iVar1 = param_1;
        pbVar2 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                     (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar2,iVar1);
        FUN_0041e5f6();
        FUN_0047467a(&DAT_004b69b0,0x25,1);
        FUN_00403340(&DAT_004b1b18,1);
        FUN_0042c4e0();
      }
    }
    else {
      iVar1 = FUN_004400a2(*(int **)(param_1 + 4));
      if (iVar1 == 0) {
        FUN_0041e5db();
        FUN_00443aed(this,param_2,1);
        iVar1 = param_1;
        pbVar2 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                     (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar2,iVar1);
        FUN_0041e5f6();
        FUN_00403340(&DAT_004b1b18,1);
        FUN_0042c4e0();
      }
      else {
        FUN_0041e5db();
        FUN_00443aed(this,param_2,1);
        if (param_3 == 0) {
          iVar1 = param_1;
          pbVar2 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
          FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                       (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar2,iVar1);
          FUN_0041e5f6();
          FUN_00403340(&DAT_004b1b18,8);
          FUN_0042c4e0();
        }
        else {
          FUN_0047467a(&DAT_004b69b0,0x21,1);
          for (local_c = 0; local_c < 0xc; local_c = local_c + 1) {
            uVar7 = 0x4000;
            puVar3 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
            puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
            FUN_0047fcfd(puVar4,puVar3,uVar7);
            bVar5 = (byte)local_c;
            iVar6 = 0x80;
            iVar1 = 0x80;
            pbVar2 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
            FUN_004303c0(pbVar2,iVar1,iVar6,bVar5);
            iVar1 = param_1;
            pbVar2 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
            FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                         (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar2,iVar1);
            FUN_0041e5f6();
            FUN_00403340(&DAT_004b1b18,1);
            FUN_0042c4e0();
          }
        }
      }
    }
  }
  return;
}

