/* Ghidra pseudocode, not original source. Address: 00423549 */

void __thiscall FUN_00423549(void *this,int param_1)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  undefined3 extraout_var;
  uint uVar4;
  undefined4 extraout_EDX;
  byte bVar5;
  int iVar6;
  uint local_10;
  
  bVar1 = FUN_0045533d(&DAT_004b4250,*(byte *)((int)this + 1),*(char *)((int)this + 0x2c9),
                       (param_1 != 0) + '\x02',*(byte *)this);
  *(byte *)((int)this + 0xc) = bVar1;
  if ((*(char *)((int)this + 0xc) != -1) &&
     (iVar3 = FUN_00420422(*(undefined1 *)this,*(byte *)((int)this + 1),*(byte *)((int)this + 0xc),
                           *(int *)((int)this + 0x4a8)), iVar3 != 0)) {
    FUN_00425349(this,param_1 != 0);
    bVar1 = 0;
    while (*(char *)((int)this + bVar1 + 0xd) != -1) {
      *(undefined1 *)((int)this + 0xc) = *(undefined1 *)((int)this + bVar1 + 0xd);
      bVar2 = FUN_0043b4b0(*(void **)((int)this + 8),
                           (int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 0xc) * 0x24),'\x02',
                           *(byte *)this);
      if (CONCAT31(extraout_var,bVar2) == 0) {
        *(undefined1 *)((int)this + bVar1 + 0x255) = 0;
      }
      else {
        *(undefined1 *)((int)this + bVar1 + 0x255) = *(undefined1 *)((int)this + 0x254);
      }
      iVar6 = 0;
      bVar5 = *(byte *)this;
      iVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 0xc) * 0x24));
      uVar4 = FUN_0043bfaa(*(void **)((int)this + 8),
                           (int *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 0xc) * 0x24),
                           &DAT_004a1b68 + iVar3 * 0x48,bVar5,iVar6);
      *(uint *)((int)this + (uint)bVar1 * 4 + 0x84) = uVar4;
      uVar4 = FUN_00420efb(this,(uint)bVar1);
      if (*(uint *)((int)this + 0x2d0) < uVar4) {
        local_10 = FUN_00420efb(this,CONCAT31((int3)((uint)extraout_EDX >> 8),bVar1));
      }
      else {
        local_10 = *(uint *)((int)this + 0x2d0);
      }
      *(uint *)((int)this + 0x2d0) = local_10;
      uVar4 = FUN_0042128b(this);
      if (*(uint *)((int)this + 0x2d4) < uVar4) {
        uVar4 = FUN_0042128b(this);
      }
      else {
        uVar4 = *(uint *)((int)this + 0x2d4);
      }
      *(uint *)((int)this + 0x2d4) = uVar4;
      uVar4 = FUN_004213a3(this,CONCAT31((int3)(uVar4 >> 8),bVar1));
      *(uint *)((int)this + (uint)bVar1 * 4 + 0x2d8) = uVar4;
      bVar1 = bVar1 + 1;
    }
    FUN_004214bf(this);
    FUN_004224a8(this);
    *(undefined4 *)((int)this + 0x4ac) = 1;
  }
  return;
}

