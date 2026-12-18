/* Ghidra pseudocode, not original source. Address: 0041084e */

int __thiscall FUN_0041084e(void *this,int param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  
  iVar2 = FUN_00410950((int)this);
  if (iVar2 == 0) {
    iVar2 = 4;
  }
  else {
    if (*(int *)((int)this + 0x14) < 0) {
      if (param_2 == 0) {
        *(undefined4 *)((int)this + 0x2c) = 1;
      }
      uVar1 = FUN_0040fce2((int)this);
      if (param_1 == 0) {
        FUN_0040fc3b(this,(uint)uVar1);
        if (param_2 == 0) {
          *(undefined4 *)((int)this + 0x2c) = 0;
        }
        return 0;
      }
    }
    iVar2 = FUN_004105a8(this,param_2);
    if ((iVar2 != 2) && (param_2 == 0)) {
      *(undefined4 *)((int)this + 0x2c) = 0;
    }
  }
  return iVar2;
}

