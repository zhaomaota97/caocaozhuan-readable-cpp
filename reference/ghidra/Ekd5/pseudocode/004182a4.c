/* Ghidra pseudocode, not original source. Address: 004182a4 */

int __fastcall FUN_004182a4(int *param_1)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  int iVar5;
  int local_10;
  undefined *local_c;
  
  local_10 = 0;
  bVar1 = false;
  local_c = &DAT_0049cf68;
  for (uVar2 = 0; uVar2 < 0x80; uVar2 = uVar2 + 1) {
    uVar3 = FUN_00418e50((int)local_c);
    if (((uVar3 & 0x8000) != 0) &&
       (((sVar4 = FUN_00418e70((int)local_c), sVar4 == 2 ||
         (sVar4 = FUN_00418e70((int)local_c), sVar4 == 1)) ||
        (sVar4 = FUN_00418e70((int)local_c), sVar4 == 0)))) {
      bVar1 = true;
    }
    local_c = local_c + 0x40;
  }
  if (bVar1) {
    local_10 = 6;
  }
  else {
    iVar5 = FUN_004100a1(param_1);
    if ((iVar5 != 0) && (local_10 = FUN_0041084e(param_1,1,0), local_10 == 4)) {
      FUN_00418e30(0x4b0770);
      FUN_00417ed2();
      (**(code **)*param_1)();
      FUN_00417966(param_1);
      FUN_00417980(param_1);
    }
    iVar5 = FUN_00410950((int)param_1);
    if ((iVar5 == 0) && (local_10 = FUN_0041084e(param_1,1,0), local_10 == 4)) {
      FUN_00418e30(0x4b0770);
      FUN_00417ed2();
      (**(code **)*param_1)();
      FUN_00417966(param_1);
      FUN_00417980(param_1);
    }
  }
  return local_10;
}

