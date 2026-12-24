/* Ghidra pseudocode, not original source. Address: 10004b0e */


/* Library Function - Single Match
    ___free_lconv_mon
   
   Library: Visual Studio 2003 Release */

void __cdecl ___free_lconv_mon(int param_1)

{
  undefined *puVar1;
  
  if (param_1 != 0) {
    puVar1 = *(undefined **)(param_1 + 0xc);
    if ((puVar1 != *(undefined **)(PTR_PTR_100087bc + 0xc)) && (puVar1 != PTR_DAT_10008798)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x10);
    if ((puVar1 != *(undefined **)(PTR_PTR_100087bc + 0x10)) && (puVar1 != PTR_DAT_1000879c)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x14);
    if ((puVar1 != *(undefined **)(PTR_PTR_100087bc + 0x14)) && (puVar1 != PTR_DAT_100087a0)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x18);
    if ((puVar1 != *(undefined **)(PTR_PTR_100087bc + 0x18)) && (puVar1 != PTR_DAT_100087a4)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x1c);
    if ((puVar1 != *(undefined **)(PTR_PTR_100087bc + 0x1c)) && (puVar1 != PTR_DAT_100087a8)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x20);
    if ((puVar1 != *(undefined **)(PTR_PTR_100087bc + 0x20)) && (puVar1 != PTR_DAT_100087ac)) {
      _free(puVar1);
    }
    puVar1 = *(undefined **)(param_1 + 0x24);
    if ((puVar1 != *(undefined **)(PTR_PTR_100087bc + 0x24)) && (puVar1 != PTR_DAT_100087b0)) {
      _free(puVar1);
    }
  }
  return;
}

