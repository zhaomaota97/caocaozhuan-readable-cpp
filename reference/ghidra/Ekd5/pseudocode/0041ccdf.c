/* Ghidra pseudocode, not original source. Address: 0041ccdf */

void __thiscall FUN_0041ccdf(void *this,int param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  undefined1 *puVar4;
  void *extraout_ECX;
  void *pvVar5;
  undefined4 extraout_EDX;
  
  if (param_1 == 0) {
    *(undefined1 *)((int)this + 3) = *(undefined1 *)((int)this + 2);
    *(undefined4 *)((int)this + 8) = *(undefined4 *)((int)this + 4);
    *(undefined4 *)((int)this + 0x10) = *(undefined4 *)((int)this + 0xc);
    pvVar5 = this;
  }
  else {
    bVar1 = FUN_0045533d(&DAT_004b4250,*(byte *)((int)this + 2),*(char *)((int)this + 0x18),'\x04',
                         *(byte *)this);
    *(byte *)((int)this + 3) = bVar1;
    if (*(char *)((int)this + 3) == -1) {
      return;
    }
    *(undefined **)((int)this + 8) = &DAT_004b2c50 + (uint)*(byte *)((int)this + 3) * 0x24;
    iVar2 = FUN_0045f670(*(undefined4 **)((int)this + 8));
    *(undefined **)((int)this + 0x10) = &DAT_004a1b68 + iVar2 * 0x48;
    pvVar5 = extraout_ECX;
  }
  iVar2 = FUN_0041c4e9(CONCAT31((int3)((uint)this >> 8),*(undefined1 *)this),
                       CONCAT31((int3)((uint)pvVar5 >> 8),*(undefined1 *)((int)this + 3)),0);
  if (iVar2 != 0) {
    uVar3 = FUN_0043c42e(*(void **)((int)this + 8),
                         CONCAT31((int3)((uint)extraout_EDX >> 8),*(undefined1 *)this));
    FUN_0041c762(this,-1);
    puVar4 = (undefined1 *)FUN_00403360(*(int *)((int)this + 8));
    puVar4 = FUN_004065a0((void *)((int)this + 0x19),puVar4);
    FUN_00455123(&DAT_004b4250,*(byte *)((int)this + 0x19),*(byte *)((int)this + 0x1a),
                 CONCAT31((int3)((uint)puVar4 >> 8),*(undefined1 *)((int)this + 2)));
    FUN_00450984(*(byte *)((int)this + 3),*(byte *)((int)this + 2),-uVar3,0,0,0,0,1);
    iVar2 = FUN_00472c90(*(int *)((int)this + 8));
    FUN_0043f6cd(*(int **)((int)this + 8),this,iVar2 + uVar3);
  }
  return;
}

