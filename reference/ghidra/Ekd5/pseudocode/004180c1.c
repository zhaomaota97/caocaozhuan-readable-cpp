/* Ghidra pseudocode, not original source. Address: 004180c1 */

int __fastcall FUN_004180c1(int *param_1)

{
  int iVar1;
  undefined4 local_8;
  
  local_8 = 0;
  iVar1 = FUN_004100a1(param_1);
  if (iVar1 != 0) {
    local_8 = FUN_0041084e(param_1,1,0);
    if (local_8 == 4) {
      FUN_00418e30(0x4b0770);
      FUN_00417ed2();
      (**(code **)*param_1)();
      FUN_00417966(param_1);
      FUN_00417980(param_1);
    }
  }
  iVar1 = FUN_00410950((int)param_1);
  if (iVar1 == 0) {
    local_8 = FUN_0041084e(param_1,1,0);
    if (local_8 == 4) {
      FUN_00418e30(0x4b0770);
      FUN_00417ed2();
      (**(code **)*param_1)();
      FUN_00417966(param_1);
      FUN_00417980(param_1);
    }
  }
  return local_8;
}

