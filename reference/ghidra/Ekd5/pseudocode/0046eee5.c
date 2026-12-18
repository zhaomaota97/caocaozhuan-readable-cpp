/* Ghidra pseudocode, not original source. Address: 0046eee5 */

void __fastcall FUN_0046eee5(int param_1)

{
  HWND pHVar1;
  int iVar2;
  undefined4 uVar3;
  tagPOINT local_20;
  tagRECT local_18;
  HWND local_8;
  
  uVar3 = 0x5cf;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x5cf);
  (**(code **)(*(int *)(param_1 + 0xc) + 0x24))(*(undefined4 *)(param_1 + 4),0x110,pHVar1,uVar3);
  iVar2 = FUN_004643df((void *)(param_1 + 0xc),10);
  local_8 = GetDlgItem(*(HWND *)(param_1 + 4),2);
  GetWindowRect(local_8,&local_18);
  local_20.x = local_18.left;
  local_20.y = local_18.top;
  ScreenToClient(*(HWND *)(param_1 + 4),&local_20);
  SetWindowPos(local_8,(HWND)0x0,local_20.x,local_20.y + iVar2,0,0,0xd);
  GetWindowRect(*(HWND *)(param_1 + 4),&local_18);
  SetWindowPos(*(HWND *)(param_1 + 4),(HWND)0x0,0,0,local_18.right - local_18.left,
               (local_18.bottom - local_18.top) + iVar2,0xe);
  FUN_004623a6(*(HWND *)(param_1 + 4),DAT_004b6a68);
  return;
}

