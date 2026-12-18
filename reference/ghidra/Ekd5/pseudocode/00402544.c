/* Ghidra pseudocode, not original source. Address: 00402544 */

int __thiscall FUN_00402544(void *this,int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)this + 0x18);
  *(int *)((int)this + 0x18) = *(int *)((int)this + 0x18) + param_1;
  return *(int *)((int)this + 0x10) + iVar1;
}

