/* Ghidra pseudocode, not original source. Address: 0040fba9 */

void __thiscall FUN_0040fba9(void *this,int param_1)

{
  ushort uVar1;
  undefined4 local_8;
  
  FUN_0040fb78((int)this);
  FUN_0040fce2((int)this);
  for (local_8 = 0; local_8 < param_1; local_8 = local_8 + 1) {
    if (*(int *)((int)this + 0x34) != 0) {
      FUN_0040fce2((int)this);
    }
    uVar1 = FUN_0040fce2((int)this);
    FUN_0040fc3b(this,(uint)uVar1);
  }
  return;
}

