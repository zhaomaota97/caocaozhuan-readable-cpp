/* Ghidra pseudocode, not original source. Address: 0045cae9 */

void __thiscall FUN_0045cae9(void *this,byte param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  
  if ((*(char *)((int)this + 8) != -1) && (*(byte *)((int)this + 8) != param_1)) {
    FUN_0045ce6d(this,(uint)*(byte *)((int)this + 8));
  }
  if (param_1 == 0xff) {
    *(undefined1 *)((int)this + 8) = 0xff;
  }
  else if ((uint)param_1 < *(uint *)((int)this + 0x110)) {
    if (*(byte *)((int)this + 8) != param_1) {
      *(byte *)((int)this + 8) = param_1;
      FUN_0045c697(this);
    }
  }
  else {
    uVar2 = FUN_0045d3a2(this,(uint)param_1);
    iVar3 = FUN_0045d3cc(this,(uint)param_1);
    iVar1 = *(int *)(*(int *)this + (uint)param_1 * 4);
    FUN_0047cae3(7);
    iVar3 = iVar3 + 0x30;
    pcVar4 = (char *)FUN_00407757(iVar1);
    iVar5 = FUN_0047fc5a(pcVar4);
    MoveToXY(&DAT_00492f38,(uVar2 >> 3) + (7U - iVar5 >> 1),iVar3);
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ed0a(&DAT_00492f38,1);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0040ecf4(&DAT_00492f38,0x28);
    FUN_0040ecbc(&DAT_00492f38,0);
    FUN_00407757(iVar1);
    FUN_0040faa0();
    FUN_0040ecf4(&DAT_00492f38,0x1f);
    FUN_0040ed0a(&DAT_00492f38,0);
    FUN_0047cae3(0);
    if (*(byte *)((int)this + 8) != param_1) {
      *(byte *)((int)this + 8) = param_1;
      FUN_0045c697(this);
    }
  }
  return;
}

