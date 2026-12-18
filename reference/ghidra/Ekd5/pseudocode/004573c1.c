/* Ghidra pseudocode, not original source. Address: 004573c1 */

undefined4 __cdecl FUN_004573c1(int *param_1)

{
  char cVar1;
  uint uVar2;
  undefined4 local_10;
  
  uVar2 = FUN_0045f670(param_1);
  cVar1 = FUN_0041df70(param_1);
  local_10 = 0;
  if ((uVar2 < 0xa2) || (0xa9 < uVar2)) {
    if ((cVar1 == '1') || (cVar1 == '2')) {
      local_10 = 1;
    }
  }
  else {
    local_10 = 1;
  }
  return local_10;
}

