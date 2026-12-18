/* Ghidra pseudocode, not original source. Address: 00401e5c */

void __thiscall FUN_00401e5c(void *this,void *param_1)

{
  bool bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  uint extraout_ECX;
  byte bVar5;
  void *extraout_EDX;
  void *pvVar6;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00484f09;
  pvStack_10 = ExceptionList;
  if (*(int *)((int)this + 0xfd0) == 0) {
    return;
  }
  ExceptionList = &pvStack_10;
  FUN_004017af((int)this);
  FUN_004018bd((int)this);
  bVar1 = true;
  SendMessageA(DAT_004b6a68,0x202,0,0);
  local_8 = 0;
  bVar5 = 0;
  do {
    if (*(byte *)this <= bVar5) {
      FUN_0040202d();
      return;
    }
    FUN_0041e5db();
    iVar3 = FUN_0040208b(this,bVar5,(uint)(bVar5 == 0));
    if ((param_1 != (void *)0x0) &&
       (*(char *)(*(int *)((int)this + (uint)bVar5 * 4 + 0x14) + 0x10) != '\0')) {
      FUN_00421f04(param_1,*(char *)(*(int *)((int)this + (uint)bVar5 * 4 + 0x14) + 0x10),
                   *(undefined1 **)((int)this + 0xfd0));
    }
    for (bVar2 = 0; bVar2 < *(byte *)((int)this + 0x2a4); bVar2 = bVar2 + 1) {
      if (iVar3 == 0) {
        uVar4 = (uint)bVar2;
        pvVar6 = this;
        if (*(int *)((int)this + uVar4 * 4 + 0xa5c) != 0) goto LAB_00401fa8;
      }
      else {
LAB_00401fa8:
        FUN_00402221(this,(uint)bVar2);
        uVar4 = extraout_ECX;
        pvVar6 = extraout_EDX;
      }
      FUN_0040227f(this,CONCAT31((int3)((uint)pvVar6 >> 8),bVar5),CONCAT31((int3)(uVar4 >> 8),bVar2)
                  );
    }
    iVar3 = FUN_0042c56b();
    if (iVar3 != 0) {
      bVar1 = false;
    }
    if (bVar1) {
      FUN_0042c4e0();
    }
    iVar3 = FUN_004031e8(this,bVar5);
    if (iVar3 != 0) {
      FUN_0040205e((int)this);
    }
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,*(int *)((int)this + 4));
    bVar5 = bVar5 + 1;
  } while( true );
}

