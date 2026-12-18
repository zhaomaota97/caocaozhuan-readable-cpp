/* Ghidra pseudocode, not original source. Address: 00472bf0 */

undefined4 __thiscall FUN_00472bf0(void *this,uint param_1)

{
  int iVar1;
  
  iVar1 = (param_1 & 0xff) * 3;
  return CONCAT31((int3)((uint)iVar1 >> 8),*(undefined1 *)((int)this + iVar1 + 0x14));
}

