/* Ghidra pseudocode, not original source. Address: 1000e599 */


/* Library Function - Multiple Matches With Different Base Names
    ___acrt_locale_free_numeric
    ___free_lconv_num
   
   Libraries: Visual Studio 2012 Release, Visual Studio 2015 Release, Visual Studio 2017 Release,
   Visual Studio 2019 Release */

void __cdecl FID_conflict____free_lconv_num(undefined4 *param_1)

{
  if (param_1 != (undefined4 *)0x0) {
    if ((undefined *)*param_1 != PTR_DAT_1001e780) {
      FUN_1000a970((undefined *)*param_1);
    }
    if ((undefined *)param_1[1] != PTR_DAT_1001e784) {
      FUN_1000a970((undefined *)param_1[1]);
    }
    if ((undefined *)param_1[2] != PTR_DAT_1001e788) {
      FUN_1000a970((undefined *)param_1[2]);
    }
    if ((undefined *)param_1[0xc] != PTR_DAT_1001e7b0) {
      FUN_1000a970((undefined *)param_1[0xc]);
    }
    if ((undefined *)param_1[0xd] != PTR_DAT_1001e7b4) {
      FUN_1000a970((undefined *)param_1[0xd]);
    }
  }
  return;
}

