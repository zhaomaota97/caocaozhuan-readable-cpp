/* Ghidra pseudocode, not original source. Address: 10001b50 */


/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_10001b50(void)

{
  int iVar1;
  HMODULE hModule;
  DWORD DVar2;
  WCHAR *pWVar3;
  WCHAR aWStack_10008 [2];
  undefined4 auStack_10004 [16383];
  uint local_8;
  
  local_8 = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  hModule = GetModuleHandleW(L"AutoDLLCore.dll");
  if (hModule == (HMODULE)0x0) {
    _memset(aWStack_10008,0,0x10000);
    DVar2 = GetModuleFileNameW(DAT_1001e998,aWStack_10008,0x8000);
    if (DVar2 == 0) {
      return;
    }
    if (0x7fff < DVar2) {
      return;
    }
    pWVar3 = aWStack_10008 + (DVar2 - 1);
    do {
      if ((*pWVar3 == L'\\') || (*pWVar3 == L'/')) break;
      pWVar3 = pWVar3 + -1;
      DVar2 = DVar2 - 1;
    } while (DVar2 != 0);
    if (0x7fff < DVar2 + 0x10) {
      return;
    }
    iVar1 = DVar2 * 2;
    (aWStack_10008 + DVar2)[0] = L'A';
    (aWStack_10008 + DVar2)[1] = L'u';
    *(undefined4 *)((int)auStack_10004 + iVar1) = 0x6f0074;
    *(undefined4 *)((int)auStack_10004 + iVar1 + 4) = 0x4c0044;
    *(undefined4 *)((int)auStack_10004 + iVar1 + 8) = 0x43004c;
    *(undefined4 *)((int)auStack_10004 + iVar1 + 0xc) = 0x72006f;
    *(undefined4 *)((int)auStack_10004 + iVar1 + 0x10) = 0x2e0065;
    *(undefined4 *)((int)auStack_10004 + iVar1 + 0x14) = 0x6c0064;
    *(undefined4 *)((int)auStack_10004 + iVar1 + 0x18) = 0x6c;
    hModule = LoadLibraryW(aWStack_10008);
    if (hModule == (HMODULE)0x0) {
      return;
    }
  }
  DAT_1001e99c = GetProcAddress(hModule,"ASave");
  DAT_1001e9a0 = GetProcAddress(hModule,"dummy");
  return;
}

