/* Ghidra pseudocode, not original source. Address: 0044cc85 */

void FUN_0044cc85(void)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  bool bVar4;
  undefined1 *puVar5;
  int *piVar6;
  undefined3 extraout_var;
  int iVar7;
  int *piVar8;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined8 uVar9;
  int iVar10;
  int iVar11;
  uint local_18;
  uint local_14;
  uint local_10;
  
  bVar3 = 0;
  local_14 = 0xf;
  local_18 = 0x23;
  puVar5 = (undefined1 *)FUN_0040e090(&DAT_004ae4c8);
  FUN_0041b51e((uint *)s_DATA_E5_0048bb60,0,puVar5);
  for (local_10 = 0; local_10 < 0x73; local_10 = local_10 + 1) {
    piVar6 = (int *)FUN_00418dd0(&DAT_00492f90,local_10);
    iVar1 = *piVar6;
    piVar8 = piVar6 + 1;
    uVar2 = piVar6[2];
    if (iVar1 != 0xffff) {
      if ((uVar2 & 3) == 0) {
        FUN_0044274c(&DAT_004b2c50 + (uint)bVar3 * 0x24,iVar1,uVar2,(char)*piVar8,
                     *(undefined1 *)((int)piVar6 + 5));
        bVar3 = bVar3 + 1;
      }
      else if (((uVar2 & 1) == 0) && ((uVar2 & 2) != 0)) {
        bVar4 = FUN_0041a190(iVar1);
        if (CONCAT31(extraout_var,bVar4) == 0) {
          iVar11 = 0;
          iVar10 = iVar1;
          iVar7 = FUN_0040e090(&DAT_004ae4c8);
          FUN_0041b606(iVar7,iVar10,iVar11);
          FUN_0044274c(&DAT_004b2c50 + local_14 * 0x24,iVar1,uVar2,(char)*piVar8,
                       *(undefined1 *)((int)piVar6 + 5));
          FUN_00442890(&DAT_004b2c50 + local_14 * 0x24,(char)piVar6[4],*(byte *)((int)piVar6 + 0x11)
                      );
          FUN_004429f9(&DAT_004b2c50 + local_14 * 0x24,0,piVar6[5],*(byte *)(piVar6 + 8));
          FUN_004429f9(&DAT_004b2c50 + local_14 * 0x24,1,piVar6[6],*(byte *)((int)piVar6 + 0x21));
          FUN_004429f9(&DAT_004b2c50 + local_14 * 0x24,2,piVar6[7],0xff);
          uVar9 = FUN_0040721b(&DAT_004a1b68 + iVar1 * 0x48,extraout_EDX);
          FUN_0043f6cd((int *)(&DAT_004b2c50 + local_14 * 0x24),(int)((ulonglong)uVar9 >> 0x20),
                       (uint)uVar9);
          uVar9 = FUN_0040724a(&DAT_004a1b68 + iVar1 * 0x48,extraout_EDX_00);
          FUN_0043f70e((int *)(&DAT_004b2c50 + local_14 * 0x24),(int)((ulonglong)uVar9 >> 0x20),
                       (uint)uVar9);
        }
        else {
          FUN_0044274c(&DAT_004b2c50 + local_14 * 0x24,iVar1,uVar2,(char)*piVar8,
                       *(undefined1 *)((int)piVar6 + 5));
        }
        FUN_00459d8b(iVar1,*(byte *)(piVar6 + 3),(uint)*(ushort *)((int)piVar6 + 0xe),
                     *(byte *)((int)piVar6 + 0xe),*(byte *)((int)piVar6 + 0xf));
        local_14 = (uint)(byte)((char)local_14 + 1);
      }
      else {
        iVar11 = 0;
        iVar10 = iVar1;
        iVar7 = FUN_0040e090(&DAT_004ae4c8);
        FUN_0041b606(iVar7,iVar10,iVar11);
        FUN_0044274c(&DAT_004b2c50 + local_18 * 0x24,iVar1,uVar2,(char)*piVar8,
                     *(undefined1 *)((int)piVar6 + 5));
        FUN_00442890(&DAT_004b2c50 + local_18 * 0x24,(char)piVar6[4],*(byte *)((int)piVar6 + 0x11));
        FUN_004429f9(&DAT_004b2c50 + local_18 * 0x24,0,piVar6[5],*(byte *)(piVar6 + 8));
        FUN_004429f9(&DAT_004b2c50 + local_18 * 0x24,1,piVar6[6],*(byte *)((int)piVar6 + 0x21));
        FUN_004429f9(&DAT_004b2c50 + local_18 * 0x24,2,piVar6[7],0xff);
        uVar9 = FUN_0040721b(&DAT_004a1b68 + iVar1 * 0x48,extraout_EDX_01);
        FUN_0043f6cd((int *)(&DAT_004b2c50 + local_18 * 0x24),(int)((ulonglong)uVar9 >> 0x20),
                     (uint)uVar9);
        uVar9 = FUN_0040724a(&DAT_004a1b68 + iVar1 * 0x48,extraout_EDX_02);
        FUN_0043f70e((int *)(&DAT_004b2c50 + local_18 * 0x24),(int)((ulonglong)uVar9 >> 0x20),
                     (uint)uVar9);
        FUN_00459d8b(iVar1,*(byte *)(piVar6 + 3),(uint)*(ushort *)((int)piVar6 + 0xe),
                     *(byte *)((int)piVar6 + 0xe),*(byte *)((int)piVar6 + 0xf));
        local_18 = (uint)(byte)((char)local_18 + 1);
      }
    }
  }
  return;
}

