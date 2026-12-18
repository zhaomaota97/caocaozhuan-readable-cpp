/* Ghidra pseudocode, not original source. Address: 0046f335 */

void __fastcall FUN_0046f335(int param_1)

{
  int iVar1;
  uint uVar2;
  HWND pHVar3;
  int nDenominator;
  int cWidth;
  int cEscapement;
  int cOrientation;
  int cWeight;
  DWORD bItalic;
  DWORD bUnderline;
  DWORD bStrikeOut;
  DWORD iCharSet;
  DWORD iOutPrecision;
  DWORD iClipPrecision;
  DWORD iQuality;
  DWORD iPitchAndFamily;
  LPCSTR pszFaceName;
  int local_cc;
  int local_c4 [4];
  char *local_b4;
  int local_b0;
  int local_ac;
  HDC local_a8;
  tagPOINT local_a4;
  int local_9c;
  int local_98;
  HGDIOBJ local_94;
  CHAR local_90 [8];
  int local_88;
  char *local_84;
  int local_80;
  HFONT local_7c;
  int local_78;
  char local_74 [64];
  tagSIZE local_34;
  tagRECT local_2c;
  char *apcStack_1c [4];
  HWND local_c;
  uint local_8;
  
  local_98 = 0;
  local_b0 = 0;
  local_b4 = *(char **)(param_1 + 0x10);
  apcStack_1c[3] = local_74;
  local_a8 = GetDC(*(HWND *)(param_1 + 4));
  pszFaceName = &DAT_0048e788;
  iPitchAndFamily = 0;
  iQuality = 0;
  iClipPrecision = 0;
  iOutPrecision = 4;
  iCharSet = 0x86;
  bStrikeOut = 0;
  bUnderline = 0;
  bItalic = 0;
  cWeight = 400;
  cOrientation = 0;
  cEscapement = 0;
  cWidth = 0;
  nDenominator = 0x48;
  iVar1 = GetDeviceCaps(local_a8,0x5a);
  iVar1 = MulDiv(9,iVar1,nDenominator);
  local_7c = CreateFontA(-iVar1,cWidth,cEscapement,cOrientation,cWeight,bItalic,bUnderline,
                         bStrikeOut,iCharSet,iOutPrecision,iClipPrecision,iQuality,iPitchAndFamily,
                         pszFaceName);
  local_94 = SelectObject(local_a8,local_7c);
  do {
    if ((*local_b4 == '\0') || (*local_b4 == '\n')) {
      *apcStack_1c[3] = '\0';
      local_ac = FUN_0047fc5a(local_74);
      if (local_ac == 0) {
        FUN_0047fc7d(local_74,&DAT_0048e790);
        local_ac = 1;
      }
      GetTextExtentPoint32A(local_a8,local_74,local_ac,&local_34);
      local_b0 = local_b0 + local_34.cy;
      if (local_34.cx < local_98) {
        local_cc = local_98;
      }
      else {
        local_cc = local_34.cx;
      }
      local_98 = local_cc;
      if (*local_b4 == '\0') break;
      apcStack_1c[3] = local_74;
    }
    else {
      *apcStack_1c[3] = *local_b4;
      apcStack_1c[3] = apcStack_1c[3] + 1;
    }
    local_b4 = local_b4 + 1;
  } while( true );
  SelectObject(local_a8,local_94);
  DeleteObject(local_7c);
  ReleaseDC(*(HWND *)(param_1 + 4),local_a8);
  local_c = GetDlgItem(*(HWND *)(param_1 + 4),0x534);
  GetWindowRect(local_c,&local_2c);
  if (local_98 < local_2c.right - local_2c.left) {
    local_98 = local_2c.right - local_2c.left;
  }
  local_c4[0] = 0;
  if (local_b0 < local_2c.bottom - local_2c.top) {
    local_c4[0] = ((local_2c.bottom - local_2c.top) - local_b0) / 2;
  }
  local_a4.x = local_2c.left;
  local_a4.y = local_2c.top;
  ScreenToClient(*(HWND *)(param_1 + 4),&local_a4);
  SetWindowPos(local_c,(HWND)0x0,local_a4.x,local_a4.y + local_c4[0],local_98,local_b0,0xc);
  local_98 = local_98 - (local_2c.right - local_2c.left);
  local_b0 = local_b0 - (local_2c.bottom - local_2c.top);
  if (local_b0 < 0) {
    local_b0 = 0;
  }
  uVar2 = GetWindowLongA(local_c,-0x10);
  local_8 = uVar2 & 0xfffffffe | *(uint *)(param_1 + 0xc);
  SetWindowLongA(local_c,-0x10,local_8);
  SetWindowTextA(local_c,*(LPCSTR *)(param_1 + 0x10));
  if (*(int *)(param_1 + 0x14) != 0) {
    SetWindowTextA(*(HWND *)(param_1 + 4),*(LPCSTR *)(param_1 + 0x14));
  }
  GetWindowRect(*(HWND *)(param_1 + 4),&local_2c);
  SetWindowPos(*(HWND *)(param_1 + 4),(HWND)0x0,0,0,(local_2c.right - local_2c.left) + local_98,
               (local_2c.bottom - local_2c.top) + local_b0,0xe);
  local_78 = 0;
  GetClientRect(*(HWND *)(param_1 + 4),&local_2c);
  local_9c = local_2c.right - local_2c.left;
  while (pHVar3 = GetWindow(local_c,2), pHVar3 != (HWND)0x0) {
    local_c = GetWindow(local_c,2);
  }
  for (; local_c != (HWND)0x0; local_c = GetWindow(local_c,3)) {
    GetClassNameA(local_c,local_90,8);
    iVar1 = __strcmpi(local_90,s_BUTTON_0048e794);
    if (iVar1 == 0) {
      if (local_78 < 3) {
        GetWindowRect(local_c,&local_2c);
        local_9c = local_9c - (local_2c.right - local_2c.left);
        apcStack_1c[local_78] = (char *)local_c;
        local_c4[local_78 + 1] = local_2c.left;
        for (local_88 = local_78; 0 < local_88; local_88 = local_88 + -1) {
          if (local_c4[local_88 + 1] < local_c4[local_88]) {
            local_84 = (char *)local_c4[local_88];
            local_c4[local_88] = local_c4[local_88 + 1];
            local_c4[local_88 + 1] = (int)local_84;
            local_84 = apcStack_1c[local_88 + -1];
            apcStack_1c[local_88 + -1] = apcStack_1c[local_88];
            apcStack_1c[local_88] = local_84;
          }
        }
        local_78 = local_78 + 1;
      }
      if (2 < local_78) break;
    }
  }
  local_80 = 0;
  for (local_88 = 0; local_88 < local_78; local_88 = local_88 + 1) {
    GetWindowRect((HWND)apcStack_1c[local_88],&local_2c);
    local_a4.x = local_2c.left;
    local_a4.y = local_2c.top;
    ScreenToClient(*(HWND *)(param_1 + 4),&local_a4);
    SetWindowPos((HWND)apcStack_1c[local_88],(HWND)0x0,
                 local_80 + (local_9c * (local_88 + 1)) / (local_78 + 1),local_a4.y + local_b0,0,0,
                 0xd);
    local_80 = local_80 + (local_2c.right - local_2c.left);
    uVar2 = GetWindowLongA((HWND)apcStack_1c[local_88],-0x10);
    if ((uVar2 & 1) == 1) {
      SetFocus((HWND)apcStack_1c[local_88]);
    }
  }
  pHVar3 = GetParent(*(HWND *)(param_1 + 4));
  FUN_004623a6(*(HWND *)(param_1 + 4),pHVar3);
  return;
}

