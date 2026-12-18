/* Ghidra pseudocode, not original source. Address: 0041e9b4 */

void __cdecl
FUN_0041e9b4(int *param_1,int param_2,int param_3,char *param_4,int param_5,int param_6,
            size_t param_7)

{
  HBITMAP h;
  int iVar1;
  uint *puVar2;
  BITMAPINFO *pBVar3;
  uint local_5c;
  tagSIZE local_54;
  HGDIOBJ local_4c;
  BITMAPINFO *local_48;
  HDC local_44;
  BITMAPINFO *local_40;
  uint local_3c [3];
  undefined2 local_30;
  undefined2 local_2e;
  undefined4 local_2c;
  uint local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  HFONT local_14;
  byte *local_10;
  HDC local_c;
  undefined4 local_8;
  
  if ((int)param_7 < 1) {
    param_7 = _strlen(param_4);
  }
  local_44 = GetDC(DAT_004b6a68);
  local_c = CreateCompatibleDC(local_44);
  local_14 = CreateFontA(-param_3,param_2,0,0,700,0,0,0,0x86,4,0,0,0,&DAT_0048b6cc);
  local_4c = SelectObject(local_c,local_14);
  GetTextExtentPoint32A(local_c,param_4,param_7,&local_54);
  local_3c[0] = 0x28;
  local_3c[1] = ((int)(local_54.cx + 0x1f + (local_54.cx + 0x1f >> 0x1f & 0x1fU)) >> 5) * 0x20;
  local_3c[2] = local_54.cy;
  local_30 = 1;
  local_2e = 1;
  local_2c = 0;
  local_28 = ((int)(local_3c[1] + ((int)local_3c[1] >> 0x1f & 7U)) >> 3) * local_54.cy;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_8 = FUN_00480ff0(0);
  local_48 = (BITMAPINFO *)FUN_00480fe0(0x30);
  FUN_00480ff0(local_8);
  if (local_48 == (BITMAPINFO *)0x0) {
    SelectObject(local_c,local_4c);
    DeleteObject(local_14);
    DeleteDC(local_c);
    ReleaseDC(DAT_004b6a68,local_44);
    FUN_00474bd7(&DAT_00486ef0);
  }
  else {
    puVar2 = local_3c;
    pBVar3 = local_48;
    for (iVar1 = 10; iVar1 != 0; iVar1 = iVar1 + -1) {
      (pBVar3->bmiHeader).biSize = *puVar2;
      puVar2 = puVar2 + 1;
      pBVar3 = (BITMAPINFO *)&(pBVar3->bmiHeader).biWidth;
    }
    local_48->bmiColors[0].rgbBlue = 0xff;
    local_48->bmiColors[0].rgbRed = 0xff;
    local_48->bmiColors[0].rgbGreen = 0xff;
    local_40 = local_48 + 1;
    *(undefined1 *)&(local_40->bmiHeader).biSize = 0;
    *(undefined1 *)((int)&local_48[1].bmiHeader.biSize + 2) = 0;
    *(undefined1 *)((int)&local_48[1].bmiHeader.biSize + 1) = 0;
    h = CreateDIBSection(local_44,local_48,0,&local_10,(HANDLE)0x0,0);
    if (h != (HBITMAP)0x0) {
      SelectObject(local_c,h);
      for (local_5c = 0; local_5c < local_28; local_5c = local_5c + 1) {
        local_10[local_5c] = 0;
      }
      SetBkColor(local_c,0xffffff);
      SetTextColor(local_c,0);
      TextOutA(local_c,0,0,param_4,param_7);
      FUN_0041ed5c((int)local_10,local_28 / local_3c[2],local_3c[2]);
      if (param_6 == 0) {
        if (param_5 == 0) {
          FUN_0047e382((byte *)*param_1,((param_1[1] + param_1[3]) - local_54.cy) / 2,local_3c[1],
                       local_3c[2],local_10);
        }
        else {
          FUN_0047e382((byte *)(((*param_1 + param_1[2]) - local_54.cx) / 2),
                       ((param_1[1] + param_1[3]) - local_54.cy) / 2,local_3c[1],local_3c[2],
                       local_10);
        }
      }
      else {
        FUN_0047e382((byte *)*param_1,param_1[1],local_3c[1],local_3c[2],local_10);
      }
    }
    FUN_00481020((undefined *)local_48);
    SelectObject(local_c,local_4c);
    DeleteObject(local_14);
    DeleteDC(local_c);
    DeleteObject(h);
    ReleaseDC(DAT_004b6a68,local_44);
  }
  return;
}

