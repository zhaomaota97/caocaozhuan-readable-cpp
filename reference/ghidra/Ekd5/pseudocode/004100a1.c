/* Ghidra pseudocode, not original source. Address: 004100a1 */

undefined4 __fastcall FUN_004100a1(int *param_1)

{
  bool bVar1;
  ushort uVar2;
  int iVar3;
  undefined4 uVar4;
  int local_28;
  int local_24;
  int local_20;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004850c9;
  local_10 = ExceptionList;
  if ((short)param_1[4] == -1) {
    ExceptionList = &local_10;
    iVar3 = FUN_00410950((int)param_1);
    if (iVar3 == 0) {
      uVar4 = 0;
    }
    else {
      iVar3 = FUN_00410970((int)param_1);
      if (iVar3 == 0) {
        FUN_0040fb78((int)param_1);
        uVar2 = FUN_0040fce2((int)param_1);
        param_1[9] = (uint)uVar2;
        FUN_00410910(&local_24);
        local_8 = 0;
        for (local_28 = 0; local_28 < param_1[9]; local_28 = local_28 + 1) {
          FUN_0040fba9(param_1,local_28);
          if (param_1[0xd] != 0) {
            FUN_0040fce2((int)param_1);
          }
          FUN_0040fce2((int)param_1);
          bVar1 = true;
          do {
            iVar3 = (**(code **)(*param_1 + 8))();
            if ((iVar3 == 1) || (iVar3 == 0)) {
              bVar1 = (bool)(bVar1 & iVar3 == 1);
            }
          } while (iVar3 != 3);
          if (bVar1) {
            FUN_0040fc66(param_1,&local_24);
          }
        }
        if ((local_24 < 0) || (local_20 < 0)) {
          local_8 = 0xffffffff;
          FUN_0042b510();
          uVar4 = 0;
        }
        else {
          FUN_0040fc1a(param_1,&local_24);
          local_8 = 0xffffffff;
          FUN_0042b510();
          uVar4 = 1;
        }
      }
      else {
        uVar4 = 0;
      }
    }
  }
  else {
    ExceptionList = &local_10;
    iVar3 = (**(code **)(*param_1 + 0xc))();
    if (iVar3 == 0) {
      *(undefined2 *)(param_1 + 4) = 0xffff;
      uVar4 = 1;
    }
    else {
      uVar4 = 0;
    }
  }
  ExceptionList = local_10;
  return uVar4;
}

