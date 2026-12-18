/* Ghidra pseudocode, not original source. Address: 00402cb5 */

void __thiscall FUN_00402cb5(void *this,int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 local_8;
  
  iVar2 = param_1 - *(int *)((int)this + 0x24) / 2;
  iVar1 = *(int *)((int)this + 0x28);
  FUN_0047d1f1(0,0,0);
  FUN_0047eba5(0);
  if (((param_3 != 0) || (*(int *)((int)this + 0x5c) != iVar2 + *(int *)((int)this + 0x38))) ||
     (*(int *)((int)this + 0x60) != *(int *)((int)this + 0x3c))) {
    if (param_3 == 0) {
      FUN_0047e09b(*(byte **)((int)this + 0x5c),*(HGLOBAL *)((int)this + 0x60),
                   *(uint *)((int)this + 0x24),*(int *)((int)this + 0x28),
                   *(byte **)((int)this + 0x50));
    }
    *(int *)((int)this + 0x5c) = iVar2 + *(int *)((int)this + 0x38);
    *(int *)((int)this + 0x60) = (param_2 - iVar1 / 2) + *(int *)((int)this + 0x3c);
    FUN_0047e251(*(int *)((int)this + 0x5c),*(int *)((int)this + 0x60),*(uint *)((int)this + 0x24),
                 *(int *)((int)this + 0x28),*(char **)((int)this + 0x50));
  }
  if (*(int *)((int)this + 0xc) == 0) {
    *(undefined4 *)((int)this + 0x54) = *(undefined4 *)((int)this + 0x44);
  }
  else if (*(int *)((int)this + 0x54) == 0) {
    iVar1 = FUN_004036c0((int)this);
    iVar1 = FUN_00402544(this,iVar1);
    *(int *)((int)this + 0x54) = iVar1;
  }
  local_8 = (undefined1 *)0x0;
  if (*(byte *)((int)this + 0x31) < 0x28) {
    local_8 = *(undefined1 **)((int)this + 0x4c);
  }
  if (*(int *)((int)this + 0x34) == 0) {
    if ((*(char *)((int)this + 0x32) == '\0') && (local_8 == (undefined1 *)0x0)) {
      FUN_0047e09b(*(byte **)((int)this + 0x5c),*(HGLOBAL *)((int)this + 0x60),
                   *(uint *)((int)this + 0x24),*(int *)((int)this + 0x28),
                   *(byte **)((int)this + 0x50));
      FUN_0047d1f1(4,0,0);
      FUN_0047e09b(*(byte **)((int)this + 0x5c),*(HGLOBAL *)((int)this + 0x60),
                   *(uint *)((int)this + 0x24),*(int *)((int)this + 0x28),
                   *(byte **)((int)this + 0x44));
    }
    else {
      FUN_0043030e(*(byte **)((int)this + 0x5c),*(HGLOBAL *)((int)this + 0x60),
                   *(uint *)((int)this + 0x24),*(int *)((int)this + 0x28),
                   *(byte **)((int)this + 0x44),*(byte **)((int)this + 0x50),
                   *(byte **)((int)this + 0x54),4,*(byte *)((int)this + 0x32),0,local_8,
                   *(byte *)((int)this + 0x33));
    }
  }
  else {
    FUN_00430369(*(byte **)((int)this + 0x5c),*(HGLOBAL *)((int)this + 0x60),
                 *(uint *)((int)this + 0x24),*(int *)((int)this + 0x28),*(byte **)((int)this + 0x44)
                 ,*(byte **)((int)this + 0x48),*(byte **)((int)this + 0x50),
                 *(byte **)((int)this + 0x54),4,local_8,*(byte *)((int)this + 0x33));
  }
  FUN_0047eba5(1);
  return;
}

