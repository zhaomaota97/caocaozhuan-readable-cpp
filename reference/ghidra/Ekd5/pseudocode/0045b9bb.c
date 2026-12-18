/* Ghidra pseudocode, not original source. Address: 0045b9bb */

void __fastcall FUN_0045b9bb(undefined4 *param_1)

{
  int iVar1;
  HWND hWnd;
  int iVar2;
  tagPOINT *lpPoint;
  tagPOINT local_1c;
  tagRECT local_14;
  
  GetWindowRect((HWND)*param_1,&local_14);
  local_1c.x = param_1[2];
  local_1c.y = param_1[3];
  iVar1 = FUN_00455e44(0x4b4250);
  if (local_1c.x < iVar1 / 2) {
    local_1c.x = local_1c.x + 0x40;
  }
  else {
    local_1c.x = local_1c.x - ((local_14.right + 0x10) - local_14.left);
  }
  local_1c.y = local_1c.y - ((local_14.bottom - local_14.top) + -0x30) / 2;
  iVar2 = (local_1c.y + local_14.bottom) - local_14.top;
  iVar1 = FUN_00455e6b(0x4b4250);
  if (iVar1 < iVar2) {
    local_1c.y = FUN_00455e6b(0x4b4250);
    local_1c.y = local_1c.y - (local_14.bottom - local_14.top);
  }
  if (local_1c.y < 0) {
    local_1c.y = 0;
  }
  lpPoint = &local_1c;
  hWnd = GetParent((HWND)*param_1);
  ClientToScreen(hWnd,lpPoint);
  SetWindowPos((HWND)*param_1,(HWND)0x0,local_1c.x,local_1c.y,0,0,0xd);
  return;
}

