/* Ghidra pseudocode, not original source. Address: 0040c812 */

int __fastcall FUN_0040c812(uint param_1)

{
  byte bVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_0040c74c(param_1);
  if (CONCAT31(extraout_var,bVar2) == 0) {
    bVar1 = *(byte *)(param_1 + 0x11);
  }
  else {
    bVar1 = *(byte *)(param_1 + 0x14);
  }
  return bVar1 - 0x12;
}

