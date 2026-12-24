/* Ghidra pseudocode, not original source. Address: 100017e5 */


/* Library Function - Single Match
    __mtinit
   
   Library: Visual Studio 2003 Release */

int __cdecl __mtinit(void)

{
  int iVar1;
  HMODULE hModule;
  DWORD *pDVar2;
  DWORD DVar3;
  
  iVar1 = __mtinitlocks();
  if (iVar1 == 0) {
    __mtterm();
    return 0;
  }
  hModule = GetModuleHandleA("kernel32.dll");
  if (hModule != (HMODULE)0x0) {
    DAT_10008964 = GetProcAddress(hModule,"FlsAlloc");
    DAT_10008968 = GetProcAddress(hModule,"FlsGetValue");
    DAT_1000896c = GetProcAddress(hModule,"FlsSetValue");
    DAT_10008970 = GetProcAddress(hModule,"FlsFree");
    if (DAT_10008968 == (FARPROC)0x0) {
      DAT_10008968 = TlsGetValue_exref;
      DAT_1000896c = TlsSetValue_exref;
      DAT_10008964 = FUN_100015c5;
      DAT_10008970 = TlsFree_exref;
    }
  }
  DAT_10008038 = (*DAT_10008964)(__freefls_4);
  if (((DAT_10008038 != -1) && (pDVar2 = _calloc(1,0x8c), pDVar2 != (DWORD *)0x0)) &&
     (iVar1 = (*DAT_1000896c)(DAT_10008038,pDVar2), iVar1 != 0)) {
    pDVar2[0x15] = (DWORD)&DAT_10008070;
    pDVar2[5] = 1;
    DVar3 = GetCurrentThreadId();
    pDVar2[1] = 0xffffffff;
    *pDVar2 = DVar3;
    return 1;
  }
  __mtterm();
  return 0;
}

