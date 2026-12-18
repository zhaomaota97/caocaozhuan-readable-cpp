/* Ghidra pseudocode, not original source. Address: 0045c119 */

void __thiscall FUN_0045c119(void *this,int *param_1,uint param_2,int param_3)

{
  ushort uVar1;
  uint uVar2;
  undefined1 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte *pbVar6;
  undefined2 extraout_var;
  byte bVar7;
  int iVar8;
  int iVar9;
  uint local_128;
  uint local_124;
  uint local_11c;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004856dc;
  local_10 = ExceptionList;
  local_11c = 0;
  ExceptionList = &local_10;
  *(undefined1 *)((int)this + 8) = 0;
  *(undefined1 *)((int)this + 9) = 0xff;
  *(undefined4 *)((int)this + 0x88) = 0;
  *(int **)this = param_1;
  FUN_004032b0(local_114);
  local_8 = 0;
  FUN_0041fb35(local_114,(uint *)s_UNIT_MOV_E5_0048bbe0);
  while (*param_1 != 0) {
    uVar2 = FUN_00406947((ushort *)*param_1);
    if ((uVar2 & 0xff) < 0x22) {
      bVar7 = (char)uVar2 * '\x03';
    }
    else {
      bVar7 = (char)uVar2 + 0x44;
    }
    puVar3 = (undefined1 *)FUN_0040e090(&DAT_004ae4c8);
    FUN_0041fc89(local_114,(uint)bVar7,puVar3);
    uVar2 = 0x900;
    puVar4 = (undefined4 *)FUN_0047fa40((void *)((int)this + 0x38),local_11c * 0x900,0,4);
    puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x3600,0,4);
    FUN_0047fcfd(puVar5,puVar4,uVar2);
    if (local_11c < param_2) {
      bVar7 = 6;
      iVar9 = 0x30;
      iVar8 = 0x30;
      pbVar6 = (byte *)FUN_0047fa40((void *)((int)this + 0x38),local_11c * 0x900,0,4);
      FUN_00430480(pbVar6,iVar8,iVar9,bVar7);
    }
    local_11c = local_11c + 1;
    param_1 = param_1 + 1;
    FUN_0047eac4();
  }
  FUN_004192c5(local_114);
  *(uint *)((int)this + 4) = local_11c;
  FUN_0045d7f4((int)this);
  for (local_124 = 0; local_124 < 0x1e; local_124 = local_124 + 1) {
    if (local_124 < *(uint *)((int)this + 4)) {
      *(undefined1 *)((int)this + local_124 + 10) = (undefined1)local_124;
    }
    else {
      *(undefined1 *)((int)this + local_124 + 10) = 0xff;
    }
  }
  for (local_124 = 0; local_124 < 0xf; local_124 = local_124 + 1) {
    if (local_124 < param_2) {
      *(undefined1 *)((int)this + local_124 + 0x28) = (undefined1)local_124;
    }
    else {
      *(undefined1 *)((int)this + local_124 + 0x28) = 0xff;
    }
  }
  FUN_0045de9c(this,DAT_0048e3b4);
  if (DAT_0048e3a8 != DAT_0048e3b4) {
    FUN_0045f7d0(this);
  }
  *(int *)((int)this + 0x10c) = param_3;
  *(uint *)((int)this + 0x110) = param_2;
  if (*(uint *)((int)this + 4) < *(uint *)((int)this + 0x10c)) {
    *(undefined4 *)((int)this + 0x10c) = *(undefined4 *)((int)this + 4);
  }
  for (local_128 = 0; local_128 < *(uint *)((int)this + 0x110); local_128 = local_128 + 1) {
    *(undefined4 *)((int)this + local_128 * 4 + 0x8c) = 1;
  }
  *(undefined4 *)((int)this + 0x108) = *(undefined4 *)((int)this + 0x110);
  for (local_124 = 0; local_124 < *(uint *)((int)this + 4); local_124 = local_124 + 1) {
    uVar1 = FUN_00409500(*(ushort **)(*(int *)this + local_124 * 4));
    *(uint *)(&DAT_004b6cf0 + local_124 * 4) = CONCAT22(extraout_var,uVar1);
  }
  for (local_124 = *(uint *)((int)this + 4); local_124 < 0x200; local_124 = local_124 + 1) {
    *(undefined4 *)(&DAT_004b6cf0 + local_124 * 4) = 0xffff;
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

