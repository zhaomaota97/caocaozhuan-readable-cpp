/* Ghidra pseudocode, not original source. Address: 00473a5b */

void __thiscall FUN_00473a5b(void *this,int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (*(int *)((int)this + 0x14) != param_1) {
    FUN_0047cae3(0);
    FUN_0041e5db();
    FUN_0047d1f1(4,0x15,0);
    iVar4 = 0;
    iVar1 = FUN_00474290((int)this);
    iVar1 = *(int *)((int)this + 4) + 0x10 + iVar1;
    iVar3 = *(int *)this + 0x10;
    iVar2 = FUN_00474290((int)this);
    FUN_0047dbc3(*(int *)this,*(int *)((int)this + 4) + iVar2,iVar3,iVar1,iVar4);
    FUN_0041e5f6();
    *(int *)((int)this + 0x14) = param_1;
    FUN_00473ae5(this,0);
  }
  return;
}

