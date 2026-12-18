/* Ghidra pseudocode, not original source. Address: 0046a1a3 */

undefined4 __thiscall FUN_0046a1a3(void *this,int param_1)

{
  POINT pt;
  LONG LVar1;
  bool bVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined3 extraout_var;
  BOOL BVar5;
  LRESULT LVar6;
  int iVar7;
  size_t sVar8;
  LPSTR pCVar9;
  HPEN h;
  HPEN h_00;
  HGDIOBJ h_01;
  undefined3 extraout_var_00;
  tagRECT *ptVar11;
  UINT UVar12;
  COLORREF CVar13;
  COLORREF CVar14;
  tagSIZE *ptVar15;
  LPDRAWTEXTPARAMS ptVar16;
  int local_68;
  tagSIZE local_50;
  HBRUSH local_48;
  HRGN local_44;
  LRESULT local_40;
  int local_3c;
  int local_38;
  undefined *local_34;
  tagPOINT local_30;
  COLORREF local_28;
  uint local_24;
  HWND local_20;
  COLORREF local_1c;
  tagRECT local_18;
  int local_8;
  uint uVar10;
  
  if ((DAT_004b68c4 & 1) == 0) {
    DAT_004b68c4 = DAT_004b68c4 | 1;
    FUN_0040ac82(&DAT_004b66a8,2,5);
    FUN_0040ac82(&DAT_004b67b4,2,5);
    FUN_00481100(0x46a693);
  }
  local_34 = &DAT_004b66a8;
  local_24 = 0x1000013;
  local_28 = 0x100001e;
  local_1c = 0xffffffff;
  bVar2 = FUN_0040b0b8((int *)&DAT_00492e20);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    local_1c = 0xffffff;
  }
  local_20 = GetDlgItem(*(HWND *)((int)this + 4),0x44a);
  SendMessageA(local_20,0x152,0,(LPARAM)&local_18);
  GetCursorPos(&local_30);
  local_30.x = local_30.x - (local_18.left + 1);
  local_30.y = local_30.y -
               (((local_18.top + *(int *)(param_1 + 0x28)) - *(int *)(param_1 + 0x20)) + 7);
  pt.y = local_30.y;
  pt.x = local_30.x;
  BVar5 = PtInRect((RECT *)(param_1 + 0x1c),pt);
  if (BVar5 != 0) {
    LVar6 = SendMessageA(local_20,0x157,0,0);
    if (LVar6 != 0) {
      local_68 = 1;
      goto LAB_0046a2bf;
    }
  }
  local_68 = 0;
LAB_0046a2bf:
  local_8 = local_68;
  if (local_68 != 0) {
    local_34 = &DAT_004b67b4;
    local_24 = 0x10000aa;
    local_28 = 0xffffff;
    local_1c = 0xffffffff;
  }
  BVar5 = IsWindowEnabled(local_20);
  if (BVar5 == 0) {
    local_28 = 0x1000018;
    local_1c = 0xffffff;
  }
  if (*(HWND *)(param_1 + 0x14) == local_20) {
    FUN_0040b540(&DAT_00492e08,*(HDC *)(param_1 + 0x18),1);
    local_30.x = 0;
    local_30.y = 0;
    local_38 = SendMessageA(local_20,0x15b,0,0);
    local_40 = SendMessageA(local_20,0x154,0,0);
    if ((local_38 != -1) && (local_40 != -1)) {
      local_30.y = local_38 * local_40;
    }
    if (0 < *(int *)(param_1 + 0x1c)) {
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -1;
      *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + 1;
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + -1;
      *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + 1;
    }
    local_44 = CreateRectRgnIndirect((RECT *)(param_1 + 0x1c));
    SelectClipRgn(*(HDC *)(param_1 + 0x18),local_44);
    iVar7 = FUN_0040ad27(local_34,*(HDC *)(param_1 + 0x18),local_24,(int *)(param_1 + 0x1c),
                         &local_30.x,0);
    if (iVar7 == 0) {
      local_48 = CreateSolidBrush(local_24);
      FillRect(*(HDC *)(param_1 + 0x18),(RECT *)(param_1 + 0x1c),local_48);
      DeleteObject(local_48);
    }
    LVar6 = SendMessageA(local_20,0x148,*(WPARAM *)(param_1 + 8),(LPARAM)&local_3c);
    if (LVar6 != -1) {
      local_18.top = *(int *)(param_1 + 0x20);
      local_18.right = *(LONG *)(param_1 + 0x24);
      local_18.bottom = *(int *)(param_1 + 0x28);
      local_18.left = *(int *)(param_1 + 0x1c) + 5;
      if (0 < *(int *)(param_1 + 0x1c)) {
        local_18.left = *(int *)(param_1 + 0x1c) + 4;
      }
      ptVar15 = &local_50;
      sVar8 = _strlen(&DAT_00486bf0);
      GetTextExtentPoint32A(*(HDC *)(param_1 + 0x18),&DAT_00486bf0,sVar8,ptVar15);
      local_18.right = local_18.left + local_50.cx;
      ptVar16 = (LPDRAWTEXTPARAMS)0x0;
      UVar12 = 0x25;
      ptVar11 = &local_18;
      iVar7 = -1;
      CVar13 = local_28;
      CVar14 = local_1c;
      pCVar9 = (LPSTR)FUN_00407757(local_3c);
      FUN_0047130c(*(HDC *)(param_1 + 0x18),pCVar9,iVar7,ptVar11,UVar12,CVar13,CVar14,ptVar16);
      local_18.left = local_18.right + 5;
      ptVar15 = &local_50;
      sVar8 = _strlen(&DAT_00486ab8);
      GetTextExtentPoint32A(*(HDC *)(param_1 + 0x18),&DAT_00486ab8,sVar8,ptVar15);
      local_18.right = local_18.left + 7 + local_50.cx;
      h = CreatePen(0,1,0xffffff);
      h_00 = CreatePen(0,1,0xc0c0c0);
      h_01 = SelectObject(*(HDC *)(param_1 + 0x18),h_00);
      MoveToEx(*(HDC *)(param_1 + 0x18),local_18.left,local_18.top,(LPPOINT)0x0);
      LVar1 = local_18.left;
      local_18.left = local_18.left + 1;
      LineTo(*(HDC *)(param_1 + 0x18),LVar1,local_18.bottom);
      SelectObject(*(HDC *)(param_1 + 0x18),h);
      MoveToEx(*(HDC *)(param_1 + 0x18),local_18.left,local_18.top,(LPPOINT)0x0);
      LVar1 = local_18.left;
      local_18.left = local_18.left + 1;
      LineTo(*(HDC *)(param_1 + 0x18),LVar1,local_18.bottom);
      SelectObject(*(HDC *)(param_1 + 0x18),h_01);
      DeleteObject(h);
      DeleteObject(h_00);
      local_18.left = local_18.left + 5;
      if (local_8 == 0) {
        BVar5 = IsWindowEnabled(local_20);
        if (BVar5 != 0) {
          uVar3 = FUN_004065d0(local_3c);
          uVar10 = CONCAT31(extraout_var_00,uVar3);
          bVar4 = FUN_00406610(local_3c);
          iVar7 = FUN_00468c7d(bVar4,uVar10);
          if (iVar7 != 0) {
            local_28 = 0x80;
          }
        }
      }
      ptVar16 = (LPDRAWTEXTPARAMS)0x0;
      UVar12 = 0x25;
      ptVar11 = &local_18;
      iVar7 = -1;
      CVar13 = local_28;
      CVar14 = local_1c;
      bVar4 = FUN_00406610(local_3c);
      FUN_0047130c(*(HDC *)(param_1 + 0x18),(&PTR_DAT_0048bea8)[bVar4],iVar7,ptVar11,UVar12,CVar13,
                   CVar14,ptVar16);
    }
    DeleteObject(local_44);
  }
  return 0;
}

