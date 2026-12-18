/* Ghidra pseudocode, not original source. Address: 0046e5ff */

undefined4 FUN_0046e5ff(HWND param_1,int *param_2)

{
  uint uVar1;
  BOOL BVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *local_20;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048597a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  uVar1 = GetWindowLongA(param_1,-0x10);
  if ((uVar1 & 0x80000000) == 0x80000000) {
    BVar2 = IsWindowVisible(param_1);
    if (BVar2 != 0) {
      piVar3 = FUN_0046e7e6((int)param_1);
      if (piVar3 == (int *)0x0) {
        iVar4 = FUN_0046e9f9(param_1);
        if ((iVar4 == 0) && (param_1 != *(HWND *)(*param_2 + 0x10))) {
          FUN_0046e70c((void *)*param_2,param_1);
          puVar5 = (undefined4 *)FUN_00480fe0(0x18);
          local_8 = 0;
          if (puVar5 == (undefined4 *)0x0) {
            local_20 = (undefined4 *)0x0;
          }
          else {
            local_20 = FUN_0040e410(puVar5);
          }
          *(undefined4 **)(*param_2 + 0xc) = local_20;
          *(undefined4 *)(*(int *)(*param_2 + 0xc) + 0x10) = *(undefined4 *)(*param_2 + 0x10);
          *param_2 = *(int *)(*param_2 + 0xc);
        }
      }
    }
  }
  ExceptionList = local_10;
  return 1;
}

