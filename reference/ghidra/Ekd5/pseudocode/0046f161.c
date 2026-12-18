/* Ghidra pseudocode, not original source. Address: 0046f161 */

void __fastcall FUN_0046f161(int param_1)

{
  UINT uValue;
  HWND pHVar1;
  HMENU hMenu;
  BOOL BVar2;
  int iVar3;
  undefined4 uVar4;
  HWND local_c;
  HWND local_8;
  
  BVar2 = 0;
  uValue = FUN_0040e1d0(0x4b0770);
  SetDlgItemInt(*(HWND *)(param_1 + 4),0x475,uValue,BVar2);
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x56e);
  FUN_0046280a((void *)(param_1 + 0x6a8),pHVar1);
  local_c = GetDlgItem(*(HWND *)(param_1 + 4),0x5b1);
  local_8 = GetDlgItem(*(HWND *)(param_1 + 4),0x3eb);
  FUN_00472281(pHVar1,0x486c78,(int)&local_c);
  SendMessageA(pHVar1,0x130c,0,0);
  EnableWindow(pHVar1,0);
  iVar3 = 0;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x3eb);
  ShowWindow(pHVar1,iVar3);
  iVar3 = 5;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x5b1);
  ShowWindow(pHVar1,iVar3);
  uVar4 = 0x5b1;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x5b1);
  (**(code **)(*(int *)(param_1 + 0x14) + 0x24))(*(undefined4 *)(param_1 + 4),0x110,pHVar1,uVar4);
  FUN_00463d83((void *)(param_1 + 0x14),0,param_1 + 0xc);
  BVar2 = 0;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),2);
  EnableWindow(pHVar1,BVar2);
  hMenu = GetSystemMenu(*(HWND *)(param_1 + 4),0);
  EnableMenuItem(hMenu,0xf060,1);
  pHVar1 = GetParent(*(HWND *)(param_1 + 4));
  FUN_004623a6(*(HWND *)(param_1 + 4),pHVar1);
  return;
}

