/* Ghidra pseudocode, not original source. Address: 00404186 */

void __thiscall FUN_00404186(void *this,int param_1)

{
  byte bVar1;
  byte bVar2;
  undefined1 *puVar3;
  int iVar4;
  HGLOBAL pvVar5;
  undefined4 *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  undefined3 uVar11;
  byte *pbVar10;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int iVar12;
  
  bVar2 = 1;
  while (*(char *)((int)this + bVar2 + 0x10) != -1) {
    *(undefined1 *)((int)this + 1) = *(undefined1 *)((int)this + bVar2 + 0x10);
    uVar11 = (undefined3)((uint)this >> 8);
    FUN_00403d85(this,CONCAT31(uVar11,bVar2));
    puVar3 = (undefined1 *)
             FUN_00403360((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
    FUN_004065a0((void *)((int)this + 0x425),puVar3);
    bVar1 = *(byte *)((int)this + 0x425);
    iVar4 = FUN_00451a93(0x4b4250);
    iVar12 = (uint)bVar1 - iVar4 / 0x30;
    bVar1 = *(byte *)((int)this + 0x426);
    iVar4 = FUN_00451aa4(0x4b4250);
    iVar4 = (uint)bVar1 - iVar4 / 0x30;
    pbVar10 = (byte *)(iVar12 * 0x30);
    pvVar5 = (HGLOBAL)(iVar4 * 0x30 + 0x38);
    if (param_1 == 0x11) {
      FUN_00403340(&DAT_004b1b18,4);
      FUN_0042c4e0();
      FUN_0041e5db();
      FUN_004036f9(iVar12,iVar4);
      iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
      if (iVar4 == 0) {
        FUN_0043eb1f(pbVar10,pvVar5,(uint)*(byte *)((int)this + 1));
      }
      else {
        puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        FUN_0045137c(pbVar10,pvVar5,0x30,0x30,
                     CONCAT31((int3)((uint)extraout_EDX >> 8),*(undefined1 *)((int)this + 1)),puVar6
                    );
        FUN_0041e5f6();
        FUN_00403340(&DAT_004b1b18,2);
        FUN_0042c4e0();
        FUN_0041e5db();
        if (*(int *)((int)this + (uint)bVar2 * 4 + 0x84) == 0) {
          if (*(int *)((int)this + (uint)bVar2 * 4 + 0x254) == 0) {
            FUN_0047467a(&DAT_004b69b0,(*(int *)((int)this + 0x604) != 0) + 0x1e,1);
          }
          else {
            FUN_0044faf1(CONCAT31(uVar11,*(undefined1 *)((int)this + 1)),
                         *(uint *)((int)this + (uint)bVar2 * 4 + 0x254),0x45,0x18);
            FUN_0047467a(&DAT_004b69b0,(*(int *)((int)this + 0x604) != 0) + 0x23,1);
          }
        }
        else {
          FUN_0044faf1(CONCAT31(uVar11,*(undefined1 *)((int)this + 1)),
                       *(uint *)((int)this + (uint)bVar2 * 4 + 0x84),0x12,0x18);
          FUN_0047467a(&DAT_004b69b0,(*(int *)((int)this + 0x604) != 0) + 0x23,1);
        }
      }
      FUN_0041e5f6();
    }
    else if (param_1 == 0x19) {
      uVar8 = *(uint *)((int)this + (uint)bVar2 * 4 + 0x84);
      uVar7 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
      uVar8 = FUN_0047fa9e(uVar7,uVar8);
      iVar9 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
      uVar7 = FUN_0040721b(&DAT_004a1b68 + iVar9 * 0x48,extraout_EDX_00);
      if (uVar8 < uVar7 / 5) {
        FUN_00442718(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24,0x20);
      }
      FUN_00403340(&DAT_004b1b18,4);
      FUN_0042c4e0();
      FUN_0041e5db();
      FUN_004036f9(iVar12,iVar4);
      FUN_0043eb1f(pbVar10,pvVar5,(uint)*(byte *)((int)this + 1));
      FUN_0041e5f6();
    }
    bVar2 = bVar2 + 1;
  }
  *(undefined1 *)((int)this + 1) = *(undefined1 *)((int)this + 0x10);
  return;
}

