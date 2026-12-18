/* Ghidra pseudocode, not original source. Address: 0046146f */

void __thiscall FUN_0046146f(void *this,HDC param_1,RECT *param_2,char *param_3,undefined4 param_4)

{
  DWORD DVar1;
  HRGN hrgn;
  undefined4 *puVar2;
  int nDenominator;
  int cWidth;
  int cEscapement;
  int cOrientation;
  int cWeight;
  DWORD bUnderline;
  DWORD bStrikeOut;
  DWORD iCharSet;
  DWORD iOutPrecision;
  DWORD iClipPrecision;
  DWORD iQuality;
  int iVar3;
  DWORD iPitchAndFamily;
  tagRECT *ptVar4;
  int iVar5;
  LPCSTR pszFaceName;
  UINT UVar6;
  COLORREF local_90;
  COLORREF local_88;
  uint local_80;
  undefined4 local_7c [7];
  HGDIOBJ local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  uint local_4c;
  tagRECT local_48;
  HFONT local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  HBRUSH local_24;
  COLORREF local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485779;
  local_10 = ExceptionList;
  local_1c = DAT_0048e61c;
  local_18 = DAT_0048e620;
  local_14 = DAT_0048e624;
  switch(param_4) {
  case 1:
    local_80 = 0x80;
    local_88 = 0x2ff0000;
    local_4c = 0xffffffff;
    ExceptionList = &local_10;
    local_90 = GetSysColor(0x12);
    break;
  case 2:
  case 4:
    local_80 = 0x140;
    local_88 = 0x2ff0000;
    local_4c = 0xffffffff;
    ExceptionList = &local_10;
    local_90 = GetSysColor(0x12);
    break;
  case 3:
    local_80 = 0x40;
    local_88 = 0x2ff0000;
    local_4c = 0xffffffff;
    ExceptionList = &local_10;
    local_90 = GetSysColor(0x12);
    break;
  case 5:
    local_80 = 0x140;
    local_88 = 0x2ff0000;
    local_4c = 0xffffffff;
    ExceptionList = &local_10;
    local_90 = GetSysColor(0x12);
    if ((*(int *)this == 0xff) && (param_3 == (char *)0x0)) {
      FUN_00480422((undefined1 *)&local_1c,&DAT_0048e640);
      param_3 = (char *)&local_1c;
    }
    break;
  case 6:
    local_80 = 0xc0;
    local_88 = 0x200ffff;
    local_4c = 0xffffffff;
    ExceptionList = &local_10;
    local_90 = GetSysColor(0x12);
    break;
  case 7:
    local_80 = 0xc0;
    local_88 = 0x200ffff;
    local_4c = 0;
    local_90 = 0x200ffff;
    ExceptionList = &local_10;
    break;
  case 8:
    local_80 = 0xc0;
    local_88 = 0x200ffff;
    local_4c = 0x100;
    local_90 = 0x2000080;
    ExceptionList = &local_10;
    if (param_3 == (char *)0x0) {
      ExceptionList = &local_10;
      FUN_00480422((undefined1 *)&local_1c,s__3d__3d_0048e628);
      param_3 = (char *)&local_1c;
    }
    break;
  case 9:
    local_80 = 0x40;
    local_88 = 0x2ff0000;
    local_4c = 0;
    local_90 = 0x200ffff;
    ExceptionList = &local_10;
    if (param_3 == (char *)0x0) {
      ExceptionList = &local_10;
      FUN_00480422((undefined1 *)&local_1c,s__3d__3d_0048e634);
      param_3 = (char *)&local_1c;
    }
    break;
  default:
    local_80 = *(uint *)((int)this + 0x10);
    local_88 = *(COLORREF *)((int)this + 0x14);
    local_4c = *(uint *)((int)this + 0x18);
    local_90 = *(COLORREF *)((int)this + 0x1c);
    ExceptionList = &local_10;
  }
  local_48.left = param_2->left;
  local_48.top = param_2->top;
  local_48.right = param_2->right;
  local_48.bottom = param_2->bottom;
  DVar1 = GetSysColor(0xf);
  local_24 = CreateSolidBrush(DVar1);
  FillRect(param_1,param_2,local_24);
  DeleteObject(local_24);
  hrgn = CreateRectRgn(local_48.left,local_48.top,local_48.right,local_48.bottom);
  SelectClipRgn(param_1,hrgn);
  local_5c = local_48.left;
  local_58 = local_48.top;
  local_54 = local_48.right;
  local_50 = local_48.bottom;
  if (*(int *)((int)this + 8) != 0) {
    local_54 = (local_48.left + (local_48.right - local_48.left) * *(int *)((int)this + 4)) /
               *(int *)((int)this + 8);
  }
  FUN_0040b830(local_7c);
  local_8 = 0;
  if (-1 < (int)local_4c) {
    iVar5 = 8;
    iVar3 = 8;
    puVar2 = (undefined4 *)FUN_0047fa40(&DAT_004aeb50,local_4c,0,4);
    FUN_0040979d(local_7c,puVar2,iVar3,iVar5);
    FUN_0040a154(local_7c,param_1,local_5c,local_58,local_54 - local_5c,local_50 - local_58);
  }
  if (*(int *)((int)this + 4) == 0) {
    if (*(int *)((int)this + 8) == 0) {
      local_34 = local_48.left;
      local_30 = local_48.top;
      local_2c = local_48.right;
      local_28 = local_48.bottom;
    }
    else {
      local_34 = local_48.left;
      local_30 = local_48.top;
      local_28 = local_48.bottom;
      local_2c = (local_48.left + (local_48.right - local_48.left) * *(int *)this) /
                 *(int *)((int)this + 8);
    }
  }
  else {
    local_34 = local_5c;
    local_30 = local_58;
    local_28 = local_50;
    local_2c = (local_5c + (local_54 - local_5c) * *(int *)this) / *(int *)((int)this + 4);
  }
  if (-1 < (int)local_80) {
    iVar5 = 8;
    iVar3 = 8;
    puVar2 = (undefined4 *)FUN_0047fa40(&DAT_004aeb50,local_80,0,4);
    FUN_0040979d(local_7c,puVar2,iVar3,iVar5);
    FUN_0040a154(local_7c,param_1,local_34,local_30,local_2c - local_34,local_28 - local_30);
  }
  if (param_3 == (char *)0x0) {
    if (*(int *)((int)this + 4) == 0) {
      FUN_00480422((undefined1 *)&local_1c,&DAT_0048e650);
    }
    else {
      FUN_00480422((undefined1 *)&local_1c,s__3d__3d_0048e644);
    }
    param_3 = (char *)&local_1c;
  }
  iVar3 = SetBkMode(param_1,1);
  pszFaceName = &DAT_0048e658;
  iPitchAndFamily = 0;
  iQuality = 0;
  iClipPrecision = 0;
  iOutPrecision = 4;
  iCharSet = 0x86;
  bStrikeOut = 0;
  bUnderline = 0;
  DVar1 = 0;
  cWeight = 400;
  cOrientation = 0;
  cEscapement = 0;
  cWidth = 0;
  nDenominator = 0x48;
  iVar5 = GetDeviceCaps(param_1,0x5a);
  iVar5 = MulDiv(9,iVar5,nDenominator);
  local_38 = CreateFontA(-iVar5,cWidth,cEscapement,cOrientation,cWeight,DVar1,bUnderline,bStrikeOut,
                         iCharSet,iOutPrecision,iClipPrecision,iQuality,iPitchAndFamily,pszFaceName)
  ;
  local_60 = SelectObject(param_1,local_38);
  SetRectRgn(hrgn,local_54,local_48.top,local_48.right,local_48.bottom);
  SelectClipRgn(param_1,hrgn);
  DVar1 = GetSysColor(8);
  local_20 = SetTextColor(param_1,DVar1);
  UVar6 = *(UINT *)((int)this + 0xc);
  ptVar4 = &local_48;
  iVar5 = FUN_0047fc5a(param_3);
  DrawTextA(param_1,param_3,iVar5,ptVar4,UVar6);
  SetRectRgn(hrgn,local_2c,local_58,local_54,local_50);
  SelectClipRgn(param_1,hrgn);
  SetTextColor(param_1,local_90);
  UVar6 = *(UINT *)((int)this + 0xc);
  ptVar4 = &local_48;
  iVar5 = FUN_0047fc5a(param_3);
  DrawTextA(param_1,param_3,iVar5,ptVar4,UVar6);
  SetRectRgn(hrgn,local_34,local_30,local_2c,local_28);
  SelectClipRgn(param_1,hrgn);
  SetTextColor(param_1,local_88);
  UVar6 = *(UINT *)((int)this + 0xc);
  ptVar4 = &local_48;
  iVar5 = FUN_0047fc5a(param_3);
  DrawTextA(param_1,param_3,iVar5,ptVar4,UVar6);
  SetRectRgn(hrgn,0,0,0,0);
  SelectClipRgn(param_1,hrgn);
  SelectObject(param_1,local_60);
  DeleteObject(local_38);
  SetBkMode(param_1,iVar3);
  DeleteObject(hrgn);
  local_8 = 0xffffffff;
  FUN_0040b890(local_7c);
  ExceptionList = local_10;
  return;
}

