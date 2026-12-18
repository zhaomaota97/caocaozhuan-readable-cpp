/* Ghidra pseudocode, not original source. Address: 0041dbbc */

void __thiscall FUN_0041dbbc(void *this,byte param_1,byte param_2)

{
  undefined1 uVar1;
  int iVar2;
  
  *(byte *)this = param_1;
  *(undefined **)((int)this + 0x14) = &DAT_004a1140 + (uint)param_1 * 0x19;
  uVar1 = FUN_00409540(*(int *)((int)this + 0x14));
  *(undefined1 *)((int)this + 1) = uVar1;
  *(byte *)((int)this + 2) = param_2;
  *(undefined **)((int)this + 4) = &DAT_004b2c50 + (uint)*(byte *)((int)this + 2) * 0x24;
  iVar2 = FUN_0045f670(*(undefined4 **)((int)this + 4));
  *(undefined **)((int)this + 0xc) = &DAT_004a1b68 + iVar2 * 0x48;
  *(undefined1 *)((int)this + 0x18) = 1;
  *(undefined4 *)((int)this + 0x1c) = 0;
  return;
}

