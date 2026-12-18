/* Ghidra pseudocode, not original source. Address: 00475cea */

void __cdecl FUN_00475cea(HMENU param_1,uint param_2)

{
  undefined4 local_8;
  
  for (local_8 = 0; local_8 < param_2; local_8 = local_8 + 1) {
    CheckMenuItem(param_1,local_8,0x400);
  }
  return;
}

