/* Ghidra pseudocode, not original source. Address: 00469c60 */

void __fastcall FUN_00469c60(void *param_1)

{
  bool bVar1;
  HWND pHVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int X;
  undefined3 extraout_var;
  HDC hdc;
  int cx;
  HWND hWndInsertAfter;
  tagRECT *ptVar6;
  UINT uFlags;
  uint local_30;
  int local_28;
  int local_20 [3];
  tagRECT local_14;
  
  local_20[0] = 0x582;
  local_20[1] = 0x583;
  local_20[2] = 0x584;
  for (local_28 = 0; local_28 < 3; local_28 = local_28 + 1) {
    pHVar2 = GetDlgItem(*(HWND *)((int)param_1 + 4),local_20[local_28]);
    FUN_0046280a((void *)((int)param_1 + local_28 * 0x14 + 0x90),pHVar2);
    uVar3 = FUN_0045f670((undefined4 *)&DAT_00492e14);
    FUN_0046337d((void *)((int)param_1 + local_28 * 0x14 + 0x90),uVar3);
  }
  pHVar2 = GetDlgItem(*(HWND *)((int)param_1 + 4),0x434);
  SetParent(DAT_004b600c,pHVar2);
  ptVar6 = &local_14;
  pHVar2 = GetDlgItem(*(HWND *)((int)param_1 + 4),0x434);
  FUN_00461b6a(pHVar2,ptVar6);
  uFlags = 0xc;
  iVar4 = DAT_004868ec + 2;
  cx = DAT_004868e8 + 2;
  iVar5 = ((local_14.top + -2 + local_14.bottom) - DAT_004868ec) / 2;
  X = ((local_14.left + -2 + local_14.right) - DAT_004868e8) / 2;
  hWndInsertAfter = (HWND)0x0;
  pHVar2 = GetDlgItem(*(HWND *)((int)param_1 + 4),0x434);
  SetWindowPos(pHVar2,hWndInsertAfter,X,iVar5,cx,iVar4,uFlags);
  MoveWindow(DAT_004b600c,0,0,DAT_004868e8,DAT_004868ec,0);
  ShowWindow(DAT_004b600c,5);
  pHVar2 = GetDlgItem(*(HWND *)((int)param_1 + 4),0x44a);
  for (local_30 = 0; local_30 < 0xae; local_30 = local_30 + 1) {
    bVar1 = FUN_0041a190(local_30);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      SendMessageA(pHVar2,0x143,0,(LPARAM)(&DAT_004a1b68 + local_30 * 0x48));
    }
  }
  SendMessageA(pHVar2,0x14e,0,0);
  FUN_00469ecb(param_1,9,(HWND)0x0);
  hdc = GetDC(pHVar2);
  iVar5 = 0x48;
  iVar4 = GetDeviceCaps(hdc,0x5a);
  iVar4 = MulDiv(9,iVar4,iVar5);
  SendMessageA(pHVar2,0x153,0xffffffff,iVar4 + 2);
  ReleaseDC(pHVar2,hdc);
  return;
}

