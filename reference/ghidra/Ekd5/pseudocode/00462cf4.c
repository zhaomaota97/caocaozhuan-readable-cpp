/* Ghidra pseudocode, not original source. Address: 00462cf4 */

void __fastcall FUN_00462cf4(int param_1)

{
  LRESULT LVar1;
  int iVar2;
  int iVar3;
  UINT uFlags;
  
  LVar1 = SendMessageA(*(HWND *)(param_1 + 8),0x173,0,0);
  if (LVar1 != 0) {
    ShowWindow(*(HWND *)(param_1 + 0xc),5);
    SendMessageA(*(HWND *)(param_1 + 8),0x172,0,0);
    uFlags = 0x26;
    iVar2 = FUN_00409c11((int *)(param_1 + 0x18));
    iVar2 = iVar2 + 2;
    iVar3 = FUN_00409bf2((int *)(param_1 + 0x18));
    SetWindowPos(*(HWND *)(param_1 + 8),(HWND)0x0,0,0,iVar3 + 2,iVar2,uFlags);
  }
  FUN_00409caa((undefined4 *)(param_1 + 0x18));
  return;
}

