/* Ghidra pseudocode, not original source. Address: 00441744 */

void __thiscall FUN_00441744(void *this,int param_1,int param_2)

{
  char cVar1;
  bool bVar2;
  byte bVar3;
  int iVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar5;
  undefined4 extraout_ECX;
  byte bVar6;
  byte bVar7;
  
  cVar1 = FUN_00418c90((int)this);
  if (cVar1 == '\x02') {
    if (param_1 == 0) {
      iVar4 = FUN_00472f30((int)this);
      if ((iVar4 != 0) && (bVar2 = FUN_0043ff54((int)this), CONCAT31(extraout_var,bVar2) != 0)) {
        FUN_0044197b(*(uint *)this);
      }
      if ((param_2 == 0) && (iVar4 = FUN_0045f670(this), iVar4 != 0)) {
        FUN_00454f10(&DAT_004b4250,CONCAT31((int3)((uint)iVar4 >> 8),*(undefined1 *)((int)this + 4))
                     ,0);
        FUN_0047467a(&DAT_004b69b0,0x10,1);
        FUN_004419b6(this,'\0');
      }
      else {
        FUN_0045503f(&DAT_004b4250,*(byte *)((int)this + 6),*(byte *)((int)this + 7));
        FUN_004419b6(this,'\x02');
      }
      FUN_00442ae4((int)this);
      FUN_0043fcc9((int)this);
      bVar2 = FUN_0041a190(*(int *)this);
      if (CONCAT31(extraout_var_00,bVar2) != 0) {
        bVar7 = 0xff;
        bVar6 = 1;
        bVar3 = FUN_004327c0((int)(&DAT_004a1b68 + *(int *)this * 0x48));
        uVar5 = FUN_0047fab5(bVar3,bVar6,bVar7);
        FUN_00443100(&DAT_004a1b68 + *(int *)this * 0x48,(char)uVar5);
      }
    }
    else {
      FUN_00454f10(&DAT_004b4250,
                   CONCAT31((int3)((uint)extraout_ECX >> 8),*(undefined1 *)((int)this + 4)),0);
      FUN_004419b6(this,'\x01');
      FUN_00442ae4((int)this);
      FUN_0043fcc9((int)this);
    }
    FUN_00443120(this,3);
    *(undefined1 *)((int)this + 0x1e) = 0;
    FUN_0044a88a(0x4b3d08);
    uVar5 = FUN_0045f670(this);
    FUN_00479a01(uVar5);
    FUN_0043fd34(this,0);
    for (bVar3 = 0; bVar3 < 0x73; bVar3 = bVar3 + 1) {
      cVar1 = FUN_0041c310((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
      if ((cVar1 == *(char *)((int)this + 4)) &&
         ((cVar1 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24)), cVar1 == '\0' ||
          (cVar1 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24)), cVar1 == '\x04')))) {
        FUN_00443140(&DAT_004b2c50 + (uint)bVar3 * 0x24,0xff);
        FUN_00442669(&DAT_004b2c50 + (uint)bVar3 * 0x24,1);
      }
    }
  }
  return;
}

