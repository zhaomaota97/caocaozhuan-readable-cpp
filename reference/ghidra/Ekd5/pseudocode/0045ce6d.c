/* Ghidra pseudocode, not original source. Address: 0045ce6d */

void __thiscall FUN_0045ce6d(void *this,uint param_1)

{
  uint uVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  byte local_918 [2304];
  int local_18;
  byte *local_14;
  HGLOBAL local_10;
  byte *local_c;
  byte *local_8;
  
  if ((param_1 != 0xff) && (*(int *)(*(int *)this + param_1 * 4) != 0)) {
    FUN_0047cae3(7);
    FUN_0041e5db();
    local_8 = (byte *)0x0;
    local_14 = (byte *)0x0;
    local_c = (byte *)FUN_0045d3a2(this,param_1);
    local_10 = (HGLOBAL)FUN_0045d3cc(this,param_1);
    FUN_0047d1f1(0,0x1f,0);
    iVar4 = 4;
    iVar3 = 0;
    uVar1 = FUN_0045d2bd(this,param_1);
    local_14 = (byte *)FUN_0047fa40((void *)((int)this + 0x4c),uVar1 * 0xe00,iVar3,iVar4);
    FUN_0047e09b(local_c,local_10,0x38,0x40,local_14);
    local_c = (byte *)FUN_0045d350(this,param_1);
    local_10 = (HGLOBAL)FUN_0045d37a(this,param_1);
    FUN_0047d1f1(4,0x1f,0);
    local_8 = (byte *)FUN_0047fa40((void *)((int)this + 0x38),param_1 * 0x900,0,4);
    if (*(int *)((int)this + param_1 * 4 + 0x8c) == 0) {
      FUN_0047e09b(local_c,local_10,0x30,0x30,local_8);
    }
    else {
      FUN_0047e251((int)local_c,(int)local_10,0x30,0x30,(char *)local_918);
      FUN_0043030e(local_c,local_10,0x30,0x30,local_8,local_918,local_918,4,0xb,0,(undefined1 *)0x0,
                   6);
    }
    local_18 = *(int *)(*(int *)this + param_1 * 4);
    MoveToXY(&DAT_00492f38,(uint)local_c >> 3,(int)local_10 + 0x20);
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ed0a(&DAT_00492f38,1);
    if (*(int *)((int)this + param_1 * 4 + 0x8c) == 0) {
      FUN_0040ecf4(&DAT_00492f38,0x3a);
      FUN_0040ec84(&DAT_00492f38,0x12);
    }
    else if (param_1 < *(uint *)((int)this + 0x110)) {
      FUN_0040ecf4(&DAT_00492f38,0x28);
      FUN_0040ec84(&DAT_00492f38,0x12);
    }
    else {
      FUN_0040ecf4(&DAT_00492f38,0x1f);
      FUN_0040ec84(&DAT_00492f38,0x12);
    }
    FUN_0040ecbc(&DAT_00492f38,0);
    FUN_004065d0(local_18);
    FUN_0040faa0();
    local_c = (byte *)FUN_0045d3a2(this,param_1);
    local_10 = (HGLOBAL)FUN_0045d3cc(this,param_1);
    iVar4 = (int)local_10 + 0x30;
    uVar1 = (uint)local_c >> 3;
    pcVar2 = (char *)FUN_00407757(local_18);
    iVar3 = FUN_0047fc5a(pcVar2);
    MoveToXY(&DAT_00492f38,uVar1 + (7U - iVar3 >> 1),iVar4);
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ecbc(&DAT_00492f38,0);
    if (*(int *)((int)this + param_1 * 4 + 0x8c) == 0) {
      FUN_0040ed0a(&DAT_00492f38,0);
      FUN_0040ec84(&DAT_00492f38,0x12);
    }
    else if (param_1 < *(uint *)((int)this + 0x110)) {
      FUN_0040ed0a(&DAT_00492f38,0);
      FUN_0040ec84(&DAT_00492f38,0x12);
    }
    else {
      FUN_0040ed0a(&DAT_00492f38,0);
      FUN_0040ec84(&DAT_00492f38,0x12);
    }
    FUN_00407757(local_18);
    FUN_0040faa0();
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0040ecf4(&DAT_00492f38,0x1f);
    FUN_0040ed0a(&DAT_00492f38,0);
    FUN_0041e5f6();
    FUN_0047d1f1(0,0x1f,0);
    FUN_0047cae3(0);
  }
  return;
}

