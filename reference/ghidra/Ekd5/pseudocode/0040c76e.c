/* Ghidra pseudocode, not original source. Address: 0040c76e */

undefined4 __fastcall FUN_0040c76e(uint param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  
  bVar1 = FUN_0040c74c(param_1);
  if ((CONCAT31(extraout_var,bVar1) == 0) || ((*(byte *)(param_1 + 0x11) & 1) != 1)) {
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

