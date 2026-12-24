/* Ghidra pseudocode, not original source. Address: 10001e7d */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __setargv
   
   Library: Visual Studio 2003 Release */

int __cdecl __setargv(void)

{
  undefined4 *puVar1;
  int iVar2;
  int in_ECX;
  int local_8;
  
  local_8 = in_ECX;
  if (DAT_1000912c == 0) {
    ___initmbctable();
  }
  DAT_10008a7c = 0;
  GetModuleFileNameA((HMODULE)0x0,&DAT_10008978,0x104);
  _DAT_10008950 = &DAT_10008978;
  parse_cmdline((undefined4 *)0x0,&local_8);
  puVar1 = _malloc(in_ECX + local_8 * 4);
  if (puVar1 == (undefined4 *)0x0) {
    iVar2 = -1;
  }
  else {
    parse_cmdline(puVar1,&local_8);
    _DAT_10008934 = local_8 + -1;
    iVar2 = 0;
    _DAT_10008938 = puVar1;
  }
  return iVar2;
}

