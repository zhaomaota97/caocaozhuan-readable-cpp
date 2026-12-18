/* Ghidra pseudocode, not original source. Address: 00484ad0 */

int __cdecl FUN_00484ad0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  HMODULE hModule;
  int iVar1;
  
  iVar1 = 0;
  if (DAT_004bd024 != (FARPROC)0x0) {
LAB_00484b20:
    if (DAT_004bd028 != (FARPROC)0x0) {
      iVar1 = (*DAT_004bd028)();
    }
    if ((iVar1 != 0) && (DAT_004bd02c != (FARPROC)0x0)) {
      iVar1 = (*DAT_004bd02c)(iVar1);
    }
    iVar1 = (*DAT_004bd024)(iVar1,param_1,param_2,param_3);
    return iVar1;
  }
  hModule = LoadLibraryA(s_user32_dll_00487b58);
  if (hModule != (HMODULE)0x0) {
    DAT_004bd024 = GetProcAddress(hModule,s_MessageBoxA_00487b4c);
    if (DAT_004bd024 != (FARPROC)0x0) {
      DAT_004bd028 = GetProcAddress(hModule,s_GetActiveWindow_00487b3c);
      DAT_004bd02c = GetProcAddress(hModule,s_GetLastActivePopup_00487b28);
      goto LAB_00484b20;
    }
  }
  return 0;
}

