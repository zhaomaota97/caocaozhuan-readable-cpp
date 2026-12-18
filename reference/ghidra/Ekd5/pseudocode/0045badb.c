/* Ghidra pseudocode, not original source. Address: 0045badb */

void __thiscall FUN_0045badb(void *this,undefined4 param_1)

{
  HWND pHVar1;
  int iVar2;
  BOOL BVar3;
  
  FUN_0045f650((void *)((int)this + 0x24),param_1);
  FUN_0045b9bb((undefined4 *)((int)this + 0x24));
  *(undefined4 *)((int)this + 0x40) = 1;
  BVar3 = *(BOOL *)((int)this + 0x34);
  iVar2 = 0x507;
  pHVar1 = (HWND)FUN_0045f670((undefined4 *)((int)this + 0x24));
  pHVar1 = GetDlgItem(pHVar1,iVar2);
  EnableWindow(pHVar1,BVar3);
  BVar3 = *(BOOL *)((int)this + 0x38);
  iVar2 = 0x508;
  pHVar1 = (HWND)FUN_0045f670((undefined4 *)((int)this + 0x24));
  pHVar1 = GetDlgItem(pHVar1,iVar2);
  EnableWindow(pHVar1,BVar3);
  BVar3 = *(BOOL *)((int)this + 0x3c);
  iVar2 = 0x509;
  pHVar1 = (HWND)FUN_0045f670((undefined4 *)((int)this + 0x24));
  pHVar1 = GetDlgItem(pHVar1,iVar2);
  EnableWindow(pHVar1,BVar3);
  BVar3 = *(BOOL *)((int)this + 0x40);
  iVar2 = 0x50b;
  pHVar1 = (HWND)FUN_0045f670((undefined4 *)((int)this + 0x24));
  pHVar1 = GetDlgItem(pHVar1,iVar2);
  EnableWindow(pHVar1,BVar3);
  return;
}

