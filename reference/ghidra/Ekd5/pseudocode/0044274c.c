/* Ghidra pseudocode, not original source. Address: 0044274c */

void __thiscall
FUN_0044274c(void *this,int param_1,uint param_2,undefined1 param_3,undefined1 param_4)

{
  bool bVar1;
  byte bVar2;
  undefined4 uVar3;
  undefined3 extraout_var;
  uint uVar4;
  undefined4 extraout_EDX;
  byte bVar5;
  byte bVar6;
  
  FUN_00443120(this,1);
  *(int *)this = param_1;
  uVar3 = FUN_00449b7b(param_2);
  FUN_0043fbd0(this,(byte)uVar3);
  uVar3 = FUN_00449ae8(param_2);
  FUN_00406670(this,(char)uVar3);
  FUN_00442b03(this,param_3,param_4,param_2 & 8,param_2 & 4);
  uVar3 = FUN_0040721b(&DAT_004a1b68 + param_1 * 0x48,extraout_EDX);
  *(undefined4 *)((int)this + 0x10) = uVar3;
  uVar3 = FUN_0040724a(&DAT_004a1b68 + param_1 * 0x48,this);
  *(undefined4 *)((int)this + 0x14) = uVar3;
  *(undefined1 *)((int)this + 0x18) = 3;
  *(undefined1 *)((int)this + 0x19) = 3;
  *(undefined1 *)((int)this + 0x1a) = 3;
  *(undefined1 *)((int)this + 0x1b) = 3;
  *(undefined1 *)((int)this + 0x1c) = 3;
  *(undefined1 *)((int)this + 0x1d) = 3;
  *(undefined1 *)((int)this + 0x1e) = 0;
  bVar1 = FUN_0041a190(param_1);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    FUN_00443160(&DAT_004a1b68 + param_1 * 0x48,0);
    FUN_00443180(&DAT_004a1b68 + param_1 * 0x48,0);
    FUN_00443100(&DAT_004a1b68 + param_1 * 0x48,0);
  }
  else {
    bVar6 = 0xff;
    bVar5 = 1;
    bVar2 = FUN_004327a0((int)(&DAT_004a1b68 + param_1 * 0x48));
    uVar4 = FUN_0047fab5(bVar2,bVar5,bVar6);
    FUN_00443160(&DAT_004a1b68 + param_1 * 0x48,(char)uVar4);
  }
  return;
}

