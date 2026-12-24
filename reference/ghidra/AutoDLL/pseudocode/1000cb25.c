/* Ghidra pseudocode, not original source. Address: 1000cb25 */


/* Library Function - Single Match
    wchar_t const * __cdecl CPtoLocaleName(int)
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

wchar_t * __cdecl CPtoLocaleName(int param_1)

{
  if (param_1 == 0x3a4) {
    return (wchar_t *)PTR_u_ja_JP_1001829c;
  }
  if (param_1 == 0x3a8) {
    return (wchar_t *)PTR_u_zh_CN_100182a0;
  }
  if (param_1 == 0x3b5) {
    return (wchar_t *)PTR_u_ko_KR_100182a4;
  }
  if (param_1 != 0x3b6) {
    return (wchar_t *)0x0;
  }
  return (wchar_t *)PTR_u_zh_TW_100182a8;
}

