/* Ghidra pseudocode, not original source. Address: 0046f9ba */

void __fastcall FUN_0046f9ba(int param_1)

{
  int iVar1;
  tagPOINT local_1c;
  tagRECT local_14;
  
  CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
  FUN_0046e982(param_1);
  GetCursorPos(&local_1c);
  GetWindowRect(*(HWND *)(param_1 + 4),&local_14);
  iVar1 = GetSystemMetrics(0);
  if (iVar1 / 2 < local_1c.x) {
    local_1c.x = local_1c.x - (local_14.right - local_14.left);
  }
  iVar1 = GetSystemMetrics(1);
  iVar1 = MulDiv(local_1c.y,local_14.bottom - local_14.top,iVar1);
  local_1c.y = local_1c.y - iVar1;
  iVar1 = GetSystemMetrics(1);
  iVar1 = iVar1 - (local_14.bottom - local_14.top);
  if (local_1c.y < 0) {
    local_1c.y = 0;
  }
  else if (iVar1 < local_1c.y) {
    local_1c.y = iVar1;
  }
  SetWindowPos(*(HWND *)(param_1 + 4),(HWND)0x0,local_1c.x,local_1c.y,0,0,0xd);
  return;
}

