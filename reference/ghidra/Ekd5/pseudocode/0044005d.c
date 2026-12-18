/* Ghidra pseudocode, not original source. Address: 0044005d */

undefined4 __fastcall FUN_0044005d(int *param_1)

{
  byte bVar1;
  undefined4 local_8;
  
  bVar1 = FUN_0043b470(param_1);
  if ((bVar1 == 2) || ((3 < bVar1 && (bVar1 < 6)))) {
    local_8 = 1;
  }
  else {
    local_8 = 0;
  }
  return local_8;
}

