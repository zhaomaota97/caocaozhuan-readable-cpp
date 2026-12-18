/* Ghidra pseudocode, not original source. Address: 00476894 */

undefined4 __cdecl FUN_00476894(HWND param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  
  InitCommonControls();
  bVar1 = FUN_00476203(param_1);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    FUN_004759bc(0);
    uVar2 = 0;
  }
  return uVar2;
}

