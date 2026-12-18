/* Ghidra pseudocode, not original source. Address: 00455ffd */

undefined4 FUN_00455ffd(undefined1 param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  
  bVar1 = FUN_0040b922();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    FUN_0040be20(&DAT_004b3d08,param_1);
    uVar2 = 1;
  }
  return uVar2;
}

