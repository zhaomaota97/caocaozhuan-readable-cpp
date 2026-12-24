/* Ghidra pseudocode, not original source. Address: 10004aaf */


/* Library Function - Single Match
    ___free_lconv_num
   
   Library: Visual Studio 2003 Release */

void __cdecl ___free_lconv_num(undefined4 *param_1)

{
  undefined *puVar1;
  
  if (param_1 != (undefined4 *)0x0) {
    puVar1 = (undefined *)*param_1;
    if ((puVar1 != *(undefined **)PTR_PTR_100087bc) && (puVar1 != PTR_DAT_1000878c)) {
      _free(puVar1);
    }
    puVar1 = (undefined *)param_1[1];
    if ((puVar1 != *(undefined **)(PTR_PTR_100087bc + 4)) && (puVar1 != PTR_DAT_10008790)) {
      _free(puVar1);
    }
    puVar1 = (undefined *)param_1[2];
    if ((puVar1 != *(undefined **)(PTR_PTR_100087bc + 8)) && (puVar1 != PTR_DAT_10008794)) {
      _free(puVar1);
    }
  }
  return;
}

