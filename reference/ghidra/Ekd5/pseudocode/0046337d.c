/* Ghidra pseudocode, not original source. Address: 0046337d */

void __thiscall FUN_0046337d(void *this,undefined4 param_1)

{
  int iVar1;
  int iVar2;
  UINT uFlags;
  
  *(undefined4 *)((int)this + 0xc) = param_1;
  if (*(int *)((int)this + 0xc) != 0) {
    uFlags = 6;
    iVar1 = FUN_0040b7bc((undefined4 *)((int)this + 0xc));
    iVar1 = iVar1 + 2;
    iVar2 = FUN_0040b78d((undefined4 *)((int)this + 0xc));
    SetWindowPos(*(HWND *)((int)this + 8),(HWND)0x0,0,0,iVar2 + 2,iVar1,uFlags);
  }
  return;
}

