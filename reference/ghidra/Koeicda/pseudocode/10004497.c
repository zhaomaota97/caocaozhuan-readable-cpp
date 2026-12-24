/* Ghidra pseudocode, not original source. Address: 10004497 */


/* Library Function - Single Match
    ___crtMessageBoxA
   
   Library: Visual Studio 2003 Release */

int __cdecl ___crtMessageBoxA(LPCSTR _LpText,LPCSTR _LpCaption,UINT _UType)

{
  HMODULE hModule;
  int iVar1;
  int iVar2;
  undefined1 local_14 [8];
  byte local_c;
  undefined1 local_8 [4];
  
  iVar2 = 0;
  if (DAT_10008c44 == (FARPROC)0x0) {
    hModule = LoadLibraryA("user32.dll");
    if ((hModule == (HMODULE)0x0) ||
       (DAT_10008c44 = GetProcAddress(hModule,"MessageBoxA"), DAT_10008c44 == (FARPROC)0x0)) {
      return 0;
    }
    DAT_10008c48 = GetProcAddress(hModule,"GetActiveWindow");
    DAT_10008c4c = GetProcAddress(hModule,"GetLastActivePopup");
    if ((DAT_10008920 == 2) &&
       (DAT_10008c54 = GetProcAddress(hModule,"GetUserObjectInformationA"),
       DAT_10008c54 != (FARPROC)0x0)) {
      DAT_10008c50 = GetProcAddress(hModule,"GetProcessWindowStation");
    }
  }
  if ((DAT_10008c50 == (FARPROC)0x0) ||
     (((iVar1 = (*DAT_10008c50)(), iVar1 != 0 &&
       (iVar1 = (*DAT_10008c54)(iVar1,1,local_14,0xc,local_8), iVar1 != 0)) && ((local_c & 1) != 0))
     )) {
    if (((DAT_10008c48 != (FARPROC)0x0) && (iVar2 = (*DAT_10008c48)(), iVar2 != 0)) &&
       (DAT_10008c4c != (FARPROC)0x0)) {
      iVar2 = (*DAT_10008c4c)(iVar2);
    }
  }
  else if (DAT_1000892c < 4) {
    _UType = _UType | 0x40000;
  }
  else {
    _UType = _UType | 0x200000;
  }
  iVar2 = (*DAT_10008c44)(iVar2,_LpText,_LpCaption,_UType);
  return iVar2;
}

