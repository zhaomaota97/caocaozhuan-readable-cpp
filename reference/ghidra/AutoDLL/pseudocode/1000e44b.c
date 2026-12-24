/* Ghidra pseudocode, not original source. Address: 1000e44b */


/* Library Function - Single Match
    __updatetlocinfoEx_nolock
   
   Library: Visual Studio 2019 Release */

undefined ** __cdecl __updatetlocinfoEx_nolock(undefined4 *param_1,undefined **param_2)

{
  undefined **ppuVar1;
  
  if ((param_2 == (undefined **)0x0) || (param_1 == (undefined4 *)0x0)) {
    param_2 = (undefined **)0x0;
  }
  else {
    ppuVar1 = (undefined **)*param_1;
    if (ppuVar1 != param_2) {
      *param_1 = param_2;
      FUN_1000e101((int)param_2);
      if (((ppuVar1 != (undefined **)0x0) &&
          (FUN_1000e349((int)ppuVar1), ppuVar1[3] == (undefined *)0x0)) &&
         (ppuVar1 != &PTR_DAT_1001e0d8)) {
        FUN_1000e17e(ppuVar1);
      }
    }
  }
  return param_2;
}

