/* Ghidra pseudocode, not original source. Address: 0041b8ef */

void __cdecl FUN_0041b8ef(HWND param_1,int param_2,ushort param_3)

{
  bool bVar1;
  HWND pHVar2;
  undefined3 extraout_var;
  
  pHVar2 = GetDlgItem(param_1,param_2);
  bVar1 = FUN_0041b8af(pHVar2);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    FUN_0040dbc6(&DAT_004b0770,param_3);
  }
  else {
    FUN_0040dba3(&DAT_004b0770,param_3);
  }
  return;
}

