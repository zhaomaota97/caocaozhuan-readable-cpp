/* Ghidra pseudocode, not original source. Address: 00471411 */

LONG __cdecl
FUN_00471411(HDC param_1,LPSTR param_2,int param_3,UINT param_4,COLORREF param_5,LPRECT param_6,
            LPDRAWTEXTPARAMS param_7,int param_8)

{
  int iVar1;
  HGDIOBJ h;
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
  tagSIZE local_14;
  HFONT local_c;
  COLORREF local_8;
  
  pszFaceName = &DAT_0048e7b4;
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
  iVar1 = GetDeviceCaps(param_1,0x5a);
  iVar1 = MulDiv(9,iVar1,nDenominator);
  local_c = CreateFontA(-iVar1,cWidth,cEscapement,cOrientation,cWeight,bItalic,bUnderline,bStrikeOut
                        ,iCharSet,iOutPrecision,iClipPrecision,iQuality,iPitchAndFamily,pszFaceName)
  ;
  h = SelectObject(param_1,local_c);
  local_8 = 0xffffffff;
  if (param_8 != 0) {
    local_8 = GetSysColor(0x14);
  }
  FUN_0047130c(param_1,param_2,param_3,param_6,param_4,param_5,local_8,param_7);
  GetTextExtentPoint32A(param_1,param_2,param_3,&local_14);
  SelectObject(param_1,h);
  DeleteObject(local_c);
  return local_14.cx;
}

