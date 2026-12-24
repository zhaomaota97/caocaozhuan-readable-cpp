/* Ghidra pseudocode, not original source. Address: 10003639 */


void FUN_10003639(void)

{
  bool bVar1;
  undefined3 extraout_var;
  int iVar2;
  
  bVar1 = ___scrt_is_ucrt_dll_in_use();
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_10009a99();
    return;
  }
  iVar2 = FUN_1000945a();
  if (iVar2 != 0) {
    return;
  }
  FUN_10009276(0,0,1);
  return;
}

