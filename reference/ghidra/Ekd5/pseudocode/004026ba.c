/* Ghidra pseudocode, not original source. Address: 004026ba */

undefined4 __fastcall FUN_004026ba(int *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  int iVar2;
  undefined4 uVar3;
  void *pvVar4;
  void *local_38;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00484f1e;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  bVar1 = FUN_00402805((int)param_1);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    uVar3 = 0;
  }
  else {
    iVar2 = FUN_004036c0((int)param_1);
    iVar2 = FUN_00402544(param_1,iVar2);
    param_1[0x14] = iVar2;
    if (param_1[3] != 0) {
      if ((void *)param_1[3] != (void *)0x0) {
        FUN_004032f0((void *)param_1[3],1);
      }
      param_1[3] = 0;
    }
    uVar3 = FUN_00480ff0(0);
    pvVar4 = (void *)FUN_00480fe0(0x140);
    local_8 = 0;
    if (pvVar4 == (void *)0x0) {
      local_38 = (void *)0x0;
    }
    else {
      local_38 = FUN_00403470(pvVar4);
    }
    local_8 = 0xffffffff;
    param_1[3] = (int)local_38;
    FUN_00480ff0(uVar3);
    if (param_1[3] != 0) {
      iVar2 = FUN_004028a6(param_1);
      if (iVar2 != 0) {
        ExceptionList = local_10;
        return 1;
      }
      if ((void *)param_1[3] != (void *)0x0) {
        FUN_004032f0((void *)param_1[3],1);
      }
      param_1[3] = 0;
    }
    uVar3 = 1;
  }
  ExceptionList = local_10;
  return uVar3;
}

