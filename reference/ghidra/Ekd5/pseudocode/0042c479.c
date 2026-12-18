/* Ghidra pseudocode, not original source. Address: 0042c479 */

int __fastcall FUN_0042c479(uint *param_1)

{
  uint uVar1;
  undefined4 local_c;
  
  uVar1 = FUN_0047eb97();
  if ((int)uVar1 < (int)*param_1) {
    local_c = FUN_0047eb97();
  }
  else {
    local_c = *param_1;
  }
  return *param_1 - local_c;
}

