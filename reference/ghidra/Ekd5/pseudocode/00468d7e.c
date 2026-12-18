/* Ghidra pseudocode, not original source. Address: 00468d7e */

undefined4 __thiscall FUN_00468d7e(void *this,byte *param_1)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 extraout_var;
  
  uVar3 = FUN_00407907(*(void **)((int)this + 0x20),*param_1);
  if (uVar3 == 0) {
    uVar4 = 0;
  }
  else {
    uVar3 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    bVar1 = (byte)uVar3;
    iVar5 = FUN_00468cdc(this,bVar1);
    if (iVar5 == 0) {
      uVar4 = 0;
    }
    else {
      FUN_00407d78(*(void **)((int)this + 0x20),CONCAT31((int3)((uint)param_1 >> 8),bVar1),*param_1,
                   param_1[2],param_1[3]);
      FUN_0046942a(this,bVar1);
      uVar2 = FUN_00409500(*(ushort **)((int)this + 0x20));
      FUN_00479a01(CONCAT22(extraout_var,uVar2));
      uVar4 = 1;
    }
  }
  return uVar4;
}

