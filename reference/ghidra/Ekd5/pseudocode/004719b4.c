/* Ghidra pseudocode, not original source. Address: 004719b4 */

/* WARNING: Removing unreachable block (ram,0x00471e55) */

void __cdecl
FUN_004719b4(HDC param_1,HWND param_2,COLORREF param_3,DWORD param_4,int param_5,undefined4 *param_6
            ,LONG *param_7)

{
  uint uVar1;
  HRGN pHVar2;
  int iVar3;
  HBRUSH hbr;
  BOOL BVar4;
  undefined3 extraout_var;
  bool bVar5;
  int nDenominator;
  RECT local_50;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  tagRECT local_20;
  uint local_10;
  uint local_c;
  int local_8;
  
  local_c = GetWindowLongA(param_2,-0x10);
  local_50.left = 0;
  local_50.top = 0;
  local_50.right = 0;
  local_50.bottom = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  GetClientRect(param_2,&local_20);
  local_30 = local_20.left;
  local_2c = local_20.top;
  local_28 = local_20.right;
  local_24 = local_20.bottom;
  local_10 = 0;
  uVar1 = SendMessageA(param_2,0xf2,0,0);
  bVar5 = (uVar1 & 4) != 4;
  switch(local_c & 0xf) {
  case 1:
    if (bVar5) {
      local_50.left = local_20.left;
      local_50.top = local_20.top;
      local_50.right = local_20.right;
      local_50.bottom = local_20.bottom;
      local_40 = local_20.left + 2;
      local_3c = local_20.top + 2;
      local_38 = local_20.right + -3;
      local_34 = local_20.bottom + -3;
      local_10 = 1;
      local_20.left = local_40;
      local_20.top = local_3c;
      local_20.right = local_38;
      local_20.bottom = local_34;
      if (param_2 == DAT_004b68f8) {
        DAT_004b68f8 = (HWND)0x0;
      }
      break;
    }
  case 0:
    local_50.left = local_20.left;
    local_50.top = local_20.top;
    local_50.right = local_20.right;
    local_50.bottom = local_20.bottom;
    if (bVar5) {
      local_40 = local_20.left + 1;
      local_3c = local_20.top + 1;
      local_38 = local_20.right + -2;
      local_34 = local_20.bottom + -2;
      local_20.left = local_40;
      local_20.top = local_3c;
      local_20.right = local_38;
      local_20.bottom = local_34;
      if (param_2 == DAT_004b68f8) {
        DAT_004b68f8 = (HWND)0x0;
      }
    }
    else {
      local_30 = local_30 + 1;
      local_2c = local_2c + 1;
      local_28 = local_28 + 1;
      local_24 = local_24 + 1;
      local_40 = local_20.left + 2;
      local_3c = local_20.top + 2;
      local_38 = local_20.right + -2;
      local_34 = local_20.bottom + -2;
      local_20.left = local_40;
      local_20.top = local_3c;
      local_20.right = local_38;
      local_20.bottom = local_34;
      if (param_2 != DAT_004b68f8) {
        CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
        DAT_004b68f8 = param_2;
      }
    }
    local_10 = 1;
    break;
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 9:
    if ((local_c & 0x20) == 0x20) {
      local_50.left = local_28 + -0xd;
      local_50.right = local_28;
      local_28 = local_28 + -0x12;
    }
    else {
      local_50.left = local_30;
      local_50.right = local_30 + 0xd;
      local_30 = local_30 + 0x12;
    }
    local_50.top = (local_2c + -0xd + local_24) / 2;
    local_50.bottom = (local_2c + 0xd + local_24) / 2;
    local_10 = 0;
    pHVar2 = CreateRectRgnIndirect(&local_20);
    SelectClipRgn(param_1,pHVar2);
    ExcludeClipRect(param_1,local_50.left,local_50.top,local_50.right,local_50.bottom);
    break;
  case 7:
    local_50.left = local_20.left;
    local_50.top = local_20.top;
    local_50.right = local_20.right;
    local_50.bottom = local_20.bottom;
    nDenominator = 0x48;
    iVar3 = GetDeviceCaps(param_1,0x5a);
    local_24 = MulDiv(9,iVar3,nDenominator);
    local_24 = local_2c + 2 + local_24;
    uVar1 = GetDialogBaseUnits();
    if ((uVar1 & 0xffff) < 9) {
      local_30 = local_30 + 9;
      local_28 = local_28 + -9;
    }
    else {
      local_30 = local_30 + 0xb;
      local_28 = local_28 + -0xb;
    }
    local_20.left = local_30;
    local_20.top = local_2c;
    local_20.right = local_28;
    local_20.bottom = local_24;
    local_40 = local_30;
    local_3c = local_2c;
    local_38 = local_28;
    local_34 = local_24;
    local_10 = 0;
    break;
  default:
    return;
  }
  if ((local_c & 0x80) != 0x80) {
    iVar3 = FUN_004710c8(param_1,param_2,param_3,&local_20.left,param_5,param_7);
    if (iVar3 == 0) {
      hbr = CreateSolidBrush(param_3);
      FillRect(param_1,&local_20,hbr);
      DeleteObject(hbr);
    }
    uVar1 = local_c & 0x2f00;
    if (uVar1 != 0x100) {
      if (uVar1 == 0x200) {
        local_10 = local_10 | 2;
      }
      else if ((uVar1 == 0x300) && (local_10 = local_10 | 1, (local_c & 0xf) == 7)) {
        local_30 = local_30 + -5;
        local_28 = local_28 + 5;
      }
    }
    if ((local_c & 0x2f00) == 0x400) {
      local_10 = local_10 | 0x20;
    }
    else if ((local_c & 0x2f00) == 0x800) {
      local_10 = local_10 | 0x28;
    }
    else if ((local_c & 0xf) == 7) {
      local_10 = local_10 | 0x20;
    }
    else {
      local_10 = local_10 | 0x24;
    }
    if (param_6 != (undefined4 *)0x0) {
      uVar1 = 3;
      BVar4 = IsWindowEnabled(param_2);
      FUN_00472403(param_1,param_6,&local_30,BVar4,uVar1);
    }
    bVar5 = FUN_0040b0b8((int *)&DAT_00492e20);
    if (CONCAT31(extraout_var,bVar5) == 0) {
      local_8 = FUN_004714e4(param_1,param_2,local_10,param_4,&local_30,(LPDRAWTEXTPARAMS)0x0,0);
    }
    else {
      local_8 = FUN_004714e4(param_1,param_2,local_10,param_4,&local_30,(LPDRAWTEXTPARAMS)0x0,1);
    }
    pHVar2 = CreateRectRgnIndirect(&local_50);
    SelectClipRgn(param_1,pHVar2);
    if ((local_c & 0xf) == 7) {
      if ((local_c & 0x2f00) == 0x200) {
        local_40 = (local_28 - local_8) + -2;
        local_38 = local_38 + 2;
      }
      else if ((local_c & 0x2f00) == 0x300) {
        local_40 = ((local_30 + local_28) - local_8) / 2 + -2;
        local_38 = (local_30 + local_28 + local_8) / 2 + 2;
      }
      else {
        local_40 = local_40 + -2;
        local_38 = local_30 + 2 + local_8;
      }
      local_30 = local_30 + -2;
      local_28 = local_28 + 2;
    }
    ExcludeClipRect(param_1,local_40,local_3c,local_38,local_34);
    DeleteObject(pHVar2);
  }
  return;
}

