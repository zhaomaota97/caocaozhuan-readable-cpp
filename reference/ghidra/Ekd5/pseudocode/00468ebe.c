/* Ghidra pseudocode, not original source. Address: 00468ebe */

undefined4 __thiscall FUN_00468ebe(void *this,byte *param_1)

{
  byte bVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  byte *pbVar17;
  HWND pHVar18;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  BOOL BVar19;
  char local_20 [8];
  uint local_18;
  int local_14;
  int local_10;
  uint local_c;
  undefined1 local_8;
  
  local_c = (uint)*param_1;
  if (*param_1 == 0xff) {
    if (*(byte *)((int)this + 0x28) < 3) {
      local_18 = FUN_004065f0(*(void **)((int)this + 0x20),
                              CONCAT31((int3)((uint)this >> 8),*(undefined1 *)((int)this + 0x28)));
      local_18 = local_18 & 0xff;
      uVar2 = FUN_004095e0(*(void **)((int)this + 0x20),
                           CONCAT31((int3)((uint)extraout_ECX >> 8),
                                    *(undefined1 *)((int)this + 0x28)));
      local_8 = (undefined1)uVar2;
    }
    else {
      local_18 = 0xff;
      local_8 = 0;
    }
  }
  else {
    uVar3 = FUN_00407907(*(void **)((int)this + 0x20),*param_1);
    if (uVar3 == 0) {
      local_18 = 0xff;
      local_c = 0xff;
    }
    else {
      uVar3 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
      local_18 = FUN_004065f0(*(void **)((int)this + 0x20),uVar3);
      local_18 = local_18 & 0xff;
      uVar3 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
      uVar2 = FUN_004095e0(*(void **)((int)this + 0x20),uVar3);
      local_8 = (undefined1)uVar2;
    }
  }
  uVar3 = FUN_00461e1b(local_c,param_1[2],5);
  uVar4 = FUN_00461e1b(local_18,local_8,5);
  local_14 = uVar3 - uVar4;
  uVar3 = FUN_00461e1b(local_c,param_1[2],6);
  uVar4 = FUN_00461e1b(local_18,local_8,6);
  uVar5 = FUN_00461e1b(local_c,param_1[2],0);
  uVar6 = FUN_00461e1b(local_18,local_8,0);
  local_10 = uVar5 - uVar6;
  uVar5 = FUN_00461e1b(local_c,param_1[2],2);
  uVar6 = FUN_00461e1b(local_18,local_8,2);
  uVar7 = FUN_00461e1b(local_c,param_1[2],1);
  uVar8 = FUN_00461e1b(local_18,local_8,1);
  uVar9 = FUN_00461e1b(local_c,param_1[2],3);
  uVar10 = FUN_00461e1b(local_18,local_8,3);
  uVar11 = FUN_00461e1b(local_c,param_1[2],4);
  uVar12 = FUN_00461e1b(local_18,local_8,4);
  uVar13 = FUN_00461e1b(local_c,param_1[2],7);
  uVar14 = FUN_00461e1b(local_18,local_8,7);
  BVar19 = 0;
  bVar1 = FUN_004065d0(*(int *)((int)this + 0x20));
  FUN_00468e1a(*(HWND *)((int)this + 4),0x471,(uint)bVar1,BVar19);
  BVar19 = 0;
  iVar15 = FUN_0040721b(*(void **)((int)this + 0x20),extraout_EDX);
  FUN_00468e1a(*(HWND *)((int)this + 4),0x495,iVar15 + local_14,BVar19);
  BVar19 = 0;
  iVar15 = FUN_0040724a(*(void **)((int)this + 0x20),extraout_EDX_00);
  FUN_00468e1a(*(HWND *)((int)this + 4),0x496,iVar15 + (uVar3 - uVar4),BVar19);
  BVar19 = 0;
  iVar15 = FUN_00407126(*(void **)((int)this + 0x20),extraout_EDX_01);
  FUN_00468e1a(*(HWND *)((int)this + 4),0x49b,iVar15 + local_10,BVar19);
  BVar19 = 0;
  iVar15 = FUN_00407188(*(void **)((int)this + 0x20),extraout_EDX_02);
  FUN_00468e1a(*(HWND *)((int)this + 4),0x49d,iVar15 + (uVar5 - uVar6),BVar19);
  BVar19 = 0;
  iVar15 = FUN_00407157(*(void **)((int)this + 0x20),extraout_EDX_03);
  FUN_00468e1a(*(HWND *)((int)this + 4),0x49c,iVar15 + (uVar7 - uVar8),BVar19);
  BVar19 = 0;
  iVar15 = FUN_004071b9(*(void **)((int)this + 0x20),extraout_EDX_04);
  FUN_00468e1a(*(HWND *)((int)this + 4),0x487,iVar15 + (uVar9 - uVar10),BVar19);
  BVar19 = 0;
  iVar15 = FUN_004071ea(*(void **)((int)this + 0x20),extraout_EDX_05);
  FUN_00468e1a(*(HWND *)((int)this + 4),0x49e,iVar15 + (uVar11 - uVar12),BVar19);
  BVar19 = 0;
  uVar16 = FUN_0040727b(*(void **)((int)this + 0x20));
  FUN_00468e1a(*(HWND *)((int)this + 4),0x49f,(uVar16 & 0xff) + (uVar13 - uVar14),BVar19);
  pbVar17 = (byte *)FUN_004693cd(this,local_20,local_14);
  pHVar18 = GetDlgItem(*(HWND *)((int)this + 4),0x3f8);
  FUN_00468e67(pHVar18,pbVar17);
  pbVar17 = (byte *)FUN_004693cd(this,local_20,uVar3 - uVar4);
  pHVar18 = GetDlgItem(*(HWND *)((int)this + 4),0x3f9);
  FUN_00468e67(pHVar18,pbVar17);
  pbVar17 = (byte *)FUN_004693cd(this,local_20,local_10);
  pHVar18 = GetDlgItem(*(HWND *)((int)this + 4),0x49a);
  FUN_00468e67(pHVar18,pbVar17);
  pbVar17 = (byte *)FUN_004693cd(this,local_20,uVar5 - uVar6);
  pHVar18 = GetDlgItem(*(HWND *)((int)this + 4),0x498);
  FUN_00468e67(pHVar18,pbVar17);
  pbVar17 = (byte *)FUN_004693cd(this,local_20,uVar7 - uVar8);
  pHVar18 = GetDlgItem(*(HWND *)((int)this + 4),0x499);
  FUN_00468e67(pHVar18,pbVar17);
  pbVar17 = (byte *)FUN_004693cd(this,local_20,uVar9 - uVar10);
  pHVar18 = GetDlgItem(*(HWND *)((int)this + 4),0x3fb);
  FUN_00468e67(pHVar18,pbVar17);
  pbVar17 = (byte *)FUN_004693cd(this,local_20,uVar11 - uVar12);
  pHVar18 = GetDlgItem(*(HWND *)((int)this + 4),0x3f7);
  FUN_00468e67(pHVar18,pbVar17);
  pbVar17 = (byte *)FUN_004693cd(this,local_20,uVar13 - uVar14);
  pHVar18 = GetDlgItem(*(HWND *)((int)this + 4),0x3fa);
  FUN_00468e67(pHVar18,pbVar17);
  return 1;
}

