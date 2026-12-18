/* Ghidra pseudocode, not original source. Address: 00403014 */

void __thiscall FUN_00403014(void *this,int param_1,int param_2)

{
  int iVar1;
  byte bVar2;
  undefined4 extraout_EDX;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00484f28;
  pvStack_10 = ExceptionList;
  ExceptionList = &pvStack_10;
  FUN_0040284f((int)this);
  if (*(int *)this == 2) {
    local_8 = 0;
    for (bVar2 = 0; bVar2 < *(byte *)((int)this + 0x1c); bVar2 = bVar2 + 1) {
      FUN_0041e5db();
      FUN_00402a2e(this,CONCAT31((int3)((uint)extraout_EDX >> 8),bVar2));
      FUN_00402cb5(this,param_1,param_2,(uint)(bVar2 == 0));
      FUN_0042c4e0();
      iVar1 = FUN_00403262((int)this);
      if (iVar1 != 0) {
        FUN_00403147((int)this);
      }
      FUN_0041e5f6();
      FUN_00403340(&DAT_004b1b18,*(int *)((int)this + 0x20));
    }
    FUN_0042c4e0();
    FUN_0047e09b(*(byte **)((int)this + 0x5c),*(HGLOBAL *)((int)this + 0x60),
                 *(uint *)((int)this + 0x24),*(int *)((int)this + 0x28),*(byte **)((int)this + 0x50)
                );
    FUN_00403123();
    return;
  }
  FUN_004025ae(this,1);
  ExceptionList = pvStack_10;
  return;
}

