/* Ghidra pseudocode, not original source. Address: 00463cfb */

void __thiscall FUN_00463cfb(void *this,byte param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 local_8;
  
  if (*(int *)((int)this + 0x18) != 0) {
    FUN_00481020(*(undefined **)((int)this + 0x18));
  }
  *(byte *)((int)this + 0x14) = param_1;
  uVar1 = FUN_00480fe0((uint)param_1 << 2);
  *(undefined4 *)((int)this + 0x18) = uVar1;
  for (local_8 = 0; local_8 < (int)(uint)param_1; local_8 = local_8 + 1) {
    *(undefined4 *)(*(int *)((int)this + 0x18) + local_8 * 4) =
         *(undefined4 *)(param_2 + local_8 * 4);
  }
  return;
}

