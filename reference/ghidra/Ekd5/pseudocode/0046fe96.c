/* Ghidra pseudocode, not original source. Address: 0046fe96 */

void __fastcall FUN_0046fe96(int param_1)

{
  HWND pHVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  HWND pHVar6;
  tagRECT *ptVar7;
  UINT UVar8;
  tagRECT local_14;
  
  ptVar7 = &local_14;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x527);
  FUN_00461b6a(pHVar1,ptVar7);
  UVar8 = 0xc;
  iVar2 = DAT_0048689c + 2;
  iVar5 = DAT_00486898 + 2;
  iVar3 = ((local_14.top + -2 + local_14.bottom) - DAT_0048689c) / 2;
  iVar4 = ((local_14.left + -2 + local_14.right) - DAT_00486898) / 2;
  pHVar6 = (HWND)0x0;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x527);
  SetWindowPos(pHVar1,pHVar6,iVar4,iVar3,iVar5,iVar2,UVar8);
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x527);
  SetParent(DAT_004b5ff8,pHVar1);
  MoveWindow(DAT_004b5ff8,0,0,DAT_00486898,DAT_0048689c,0);
  ptVar7 = &local_14;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x528);
  FUN_00461b6a(pHVar1,ptVar7);
  UVar8 = 0xc;
  iVar5 = DAT_004868ac + 2;
  iVar2 = DAT_004868a8 + 2;
  iVar3 = ((local_14.top + -2 + local_14.bottom) - DAT_004868ac) / 2;
  iVar4 = ((local_14.left + -2 + local_14.right) - DAT_004868a8) / 2;
  pHVar6 = (HWND)0x0;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x528);
  SetWindowPos(pHVar1,pHVar6,iVar4,iVar3,iVar2,iVar5,UVar8);
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x528);
  SetParent(DAT_004b5ffc,pHVar1);
  MoveWindow(DAT_004b5ffc,0,0,DAT_004868a8,DAT_004868ac,0);
  ShowWindow(DAT_004b5ff8,5);
  ShowWindow(DAT_004b5ffc,5);
  return;
}

