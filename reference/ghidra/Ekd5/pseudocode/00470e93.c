/* Ghidra pseudocode, not original source. Address: 00470e93 */

void __fastcall FUN_00470e93(int param_1)

{
  HWND pHVar1;
  uint uVar2;
  HWND pHVar3;
  int iVar4;
  LONG X;
  int iVar5;
  int iVar6;
  LPCSTR pCVar7;
  int iVar8;
  int cy;
  UINT UVar9;
  tagRECT *ptVar10;
  tagRECT local_38;
  int local_28;
  tagRECT local_24;
  tagRECT local_14;
  
  FUN_0046d0c8((void *)(param_1 + 0xc),0x15b,*(HWND *)(param_1 + 4));
  UVar9 = 5;
  iVar8 = 0;
  iVar6 = 0;
  iVar5 = 0;
  iVar4 = 0;
  pHVar3 = (HWND)0x0;
  pHVar1 = (HWND)FUN_0041a170(param_1 + 0xc);
  SetWindowPos(pHVar1,pHVar3,iVar4,iVar5,iVar6,iVar8,UVar9);
  ptVar10 = &local_14;
  pHVar1 = (HWND)FUN_0041a170(param_1 + 0xc);
  GetWindowRect(pHVar1,ptVar10);
  GetClientRect(*(HWND *)(param_1 + 4),&local_38);
  ptVar10 = &local_24;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),2);
  FUN_00461b6a(pHVar1,ptVar10);
  local_28 = (local_14.right - local_14.left) - (local_38.right - local_38.left);
  iVar6 = local_14.bottom - local_14.top;
  uVar2 = GetDialogBaseUnits();
  iVar6 = iVar6 - (local_24.top - uVar2 / 0x20000);
  UVar9 = 5;
  cy = 0;
  iVar8 = 0;
  iVar4 = local_24.top + iVar6;
  iVar5 = local_24.left + local_28;
  pHVar3 = (HWND)0x0;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),2);
  SetWindowPos(pHVar1,pHVar3,iVar5,iVar4,iVar8,cy,UVar9);
  ptVar10 = &local_14;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x59d);
  FUN_00461b6a(pHVar1,ptVar10);
  UVar9 = 5;
  iVar8 = 0;
  iVar5 = 0;
  iVar4 = local_14.top + iVar6;
  pHVar3 = (HWND)0x0;
  X = local_14.left;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x59d);
  SetWindowPos(pHVar1,pHVar3,X,iVar4,iVar5,iVar8,UVar9);
  GetWindowRect(*(HWND *)(param_1 + 4),&local_14);
  local_14.right = (local_14.right - local_14.left) + local_28;
  local_14.left = 0;
  local_14.bottom = (local_14.bottom - local_14.top) + iVar6;
  local_14.top = 0;
  SetWindowPos(*(HWND *)(param_1 + 4),(HWND)0x0,0,0,local_14.right,local_14.bottom,6);
  FUN_004623a6(*(HWND *)(param_1 + 4),DAT_004b6a68);
  FUN_00473140(param_1 + 0xc);
  FUN_00472840(param_1 + 0xc);
  pCVar7 = &DAT_00486ec8;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x59d);
  FUN_00461ddc(pHVar1,pCVar7);
  iVar4 = 5;
  pHVar1 = (HWND)FUN_0041a170(param_1 + 0xc);
  ShowWindow(pHVar1,iVar4);
  return;
}

