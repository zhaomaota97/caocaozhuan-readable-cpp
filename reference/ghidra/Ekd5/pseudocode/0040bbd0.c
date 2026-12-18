/* Ghidra pseudocode, not original source. Address: 0040bbd0 */

void __cdecl FUN_0040bbd0(undefined1 param_1,undefined1 param_2)

{
  bool bVar1;
  undefined3 extraout_var;
  
  FUN_0040be00(&DAT_004ac63c,param_1);
  bVar1 = FUN_0040b922();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    FUN_0040be20(&DAT_004ac63c,param_2);
  }
  else {
    FUN_0040be20(&DAT_004ac63c,0xff);
  }
  DAT_004abf9c = DAT_004abf9c | 2;
  return;
}

