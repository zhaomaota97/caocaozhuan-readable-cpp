/* Ghidra pseudocode, not original source. Address: 0046c7a0 */

void __thiscall FUN_0046c7a0(void *this,int param_1)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  LRESULT LVar4;
  int iVar5;
  HIMAGELIST p_Var6;
  int iVar7;
  COLORREF color;
  HFONT h;
  HGDIOBJ ho;
  uint uVar8;
  int cWidth;
  int cEscapement;
  int cOrientation;
  int cWeight;
  DWORD bItalic;
  DWORD bUnderline;
  DWORD bStrikeOut;
  DWORD iCharSet;
  DWORD iOutPrecision;
  HDC pHVar9;
  DWORD iClipPrecision;
  DWORD iQuality;
  LONG LVar10;
  DWORD iPitchAndFamily;
  UINT UVar11;
  LPCSTR pszFaceName;
  int local_6c;
  HGDIOBJ local_68;
  COLORREF local_64;
  undefined4 local_5c;
  uint local_58;
  tagRECT local_3c;
  CHAR local_2c [32];
  WPARAM local_c;
  UINT local_8;
  
  uVar3 = FUN_00463f9c(this,*(undefined4 *)(param_1 + 8));
  bVar1 = (byte)uVar3;
  local_3c.left = *(int *)(param_1 + 0x1c);
  local_3c.top = *(int *)(param_1 + 0x20);
  local_3c.right = *(int *)(param_1 + 0x24);
  local_3c.bottom = *(LONG *)(param_1 + 0x28);
  (**(code **)(*(int *)this + 0x18))(param_1);
  local_5c = 1;
  local_64 = 0xffffffff;
  local_68 = (HGDIOBJ)0x0;
  for (local_c = 0; (int)local_c < (int)(uint)*(byte *)((int)this + 0x14); local_c = local_c + 1) {
    SendMessageA(*(HWND *)((int)this + 0x10),0x1019,local_c,(LPARAM)&local_5c);
    uVar8 = local_58 & 3;
    if (uVar8 == 0) {
      local_8 = 0x8024;
    }
    else if (uVar8 == 1) {
      local_8 = 0x8026;
    }
    else if (uVar8 == 2) {
      local_8 = 0x8025;
    }
    else {
      local_8 = 0x8024;
    }
    LVar4 = SendMessageA(*(HWND *)((int)this + 0x10),0x101d,local_c,0);
    local_3c.right = local_3c.left + -5 + LVar4;
    if (local_c == 0) {
      UVar11 = 0;
      iVar5 = local_3c.left + 1;
      pHVar9 = *(HDC *)(param_1 + 0x18);
      uVar8 = uVar3 & 0xff;
      LVar10 = local_3c.top;
      p_Var6 = (HIMAGELIST)SendMessageA(*(HWND *)((int)this + 0x10),0x1002,1,0);
      ImageList_Draw(p_Var6,uVar8,pHVar9,iVar5,LVar10,UVar11);
      LVar10 = local_3c.left;
      local_6c = local_3c.left + 0x32;
      local_3c.left = local_3c.left + 0x35;
      iVar5 = FUN_00420ab6(bVar1);
      if (iVar5 != 0) {
        UVar11 = 0;
        iVar5 = local_3c.top + 0x20;
        pHVar9 = *(HDC *)(param_1 + 0x18);
        bVar2 = FUN_0041c330(0x4af4c0);
        uVar8 = (uint)bVar2;
        p_Var6 = (HIMAGELIST)FUN_0045f670((undefined4 *)&DAT_00492e0c);
        ImageList_Draw(p_Var6,uVar8,pHVar9,local_6c,iVar5,UVar11);
        local_6c = LVar10 + 0x43;
      }
      iVar5 = FUN_00420b17(bVar1);
      if (iVar5 != 0) {
        UVar11 = 0;
        iVar7 = local_3c.top + 0x20;
        pHVar9 = *(HDC *)(param_1 + 0x18);
        iVar5 = local_6c;
        bVar2 = FUN_0041c330(0x4af61e);
        uVar8 = (uint)bVar2;
        p_Var6 = (HIMAGELIST)FUN_0045f670((undefined4 *)&DAT_00492e0c);
        ImageList_Draw(p_Var6,uVar8,pHVar9,iVar5,iVar7,UVar11);
        local_6c = local_6c + 0x11;
      }
      iVar5 = FUN_00420b98(bVar1);
      if (iVar5 != 0) {
        UVar11 = 0;
        iVar7 = local_3c.top + 0x20;
        pHVar9 = *(HDC *)(param_1 + 0x18);
        iVar5 = local_6c;
        bVar2 = FUN_0041c330(0x4af8da);
        uVar8 = (uint)bVar2;
        p_Var6 = (HIMAGELIST)FUN_0045f670((undefined4 *)&DAT_00492e0c);
        ImageList_Draw(p_Var6,uVar8,pHVar9,iVar5,iVar7,UVar11);
        local_6c = local_6c + 0x11;
      }
      iVar5 = FUN_00420b42(bVar1);
      if (iVar5 != 0) {
        UVar11 = 0;
        iVar5 = local_3c.top + 0x20;
        pHVar9 = *(HDC *)(param_1 + 0x18);
        bVar2 = FUN_0041c330(0x4af77c);
        uVar8 = (uint)bVar2;
        p_Var6 = (HIMAGELIST)FUN_0045f670((undefined4 *)&DAT_00492e0c);
        ImageList_Draw(p_Var6,uVar8,pHVar9,local_6c,iVar5,UVar11);
      }
      wsprintfA(local_2c,&DAT_0048e754,(&PTR_DAT_0048bdb0)[uVar3 & 0xff]);
    }
    else {
      local_3c.left = local_3c.left + 5;
      color = (**(code **)(*(int *)this + 0x58))
                        (local_2c,*(undefined1 *)(*(int *)((int)this + 0x18) + local_c * 4),
                         CONCAT31((int3)((uint)local_3c.right >> 8),bVar1));
      local_64 = SetTextColor(*(HDC *)(param_1 + 0x18),color);
      pszFaceName = &DAT_0048e758;
      iPitchAndFamily = 0;
      iQuality = 0;
      iClipPrecision = 0;
      iOutPrecision = 4;
      iCharSet = 0x86;
      bStrikeOut = 0;
      bUnderline = 0;
      bItalic = 0;
      cWeight = 700;
      cOrientation = 0;
      cEscapement = 0;
      cWidth = 0;
      iVar7 = 0x3c;
      iVar5 = GetDeviceCaps(*(HDC *)(param_1 + 0x18),0x5a);
      iVar5 = MulDiv(9,iVar5,iVar7);
      h = CreateFontA(-iVar5,cWidth,cEscapement,cOrientation,cWeight,bItalic,bUnderline,bStrikeOut,
                      iCharSet,iOutPrecision,iClipPrecision,iQuality,iPitchAndFamily,pszFaceName);
      local_68 = SelectObject(*(HDC *)(param_1 + 0x18),h);
    }
    FUN_00464d62(this,param_1,local_2c,&local_3c,local_8);
    local_3c.left = local_3c.right + 5;
    if (local_64 != 0xffffffff) {
      SetTextColor(*(HDC *)(param_1 + 0x18),local_64);
      local_64 = 0xffffffff;
    }
    if (local_68 != (HGDIOBJ)0x0) {
      ho = SelectObject(*(HDC *)(param_1 + 0x18),local_68);
      DeleteObject(ho);
      local_68 = (HGDIOBJ)0x0;
    }
  }
  return;
}

