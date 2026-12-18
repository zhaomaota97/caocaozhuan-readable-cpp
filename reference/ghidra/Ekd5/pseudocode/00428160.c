/* Ghidra pseudocode, not original source. Address: 00428160 */

void FUN_00428160(void)

{
  ushort uVar1;
  undefined2 *local_8;
  
  FUN_00427f8e();
  local_8 = &DAT_0049f1c0;
  for (uVar1 = 0; uVar1 < 4000; uVar1 = uVar1 + 1) {
    *local_8 = 9;
    local_8 = local_8 + 1;
  }
  FUN_00427ff2();
  return;
}

