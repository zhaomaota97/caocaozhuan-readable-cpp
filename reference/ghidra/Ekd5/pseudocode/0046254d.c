/* Ghidra pseudocode, not original source. Address: 0046254d */

undefined4 __thiscall FUN_0046254d(void *this,int param_1,undefined4 param_2)

{
  void *pvVar1;
  undefined4 uVar2;
  undefined4 *local_30;
  undefined4 *local_2c;
  int *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004857de;
  local_10 = ExceptionList;
  if (*(int *)this == 0) {
    ExceptionList = &local_10;
    pvVar1 = (void *)FUN_00480fe0(0xc);
    local_8 = 0;
    if (pvVar1 == (void *)0x0) {
      local_2c = (undefined4 *)0x0;
    }
    else {
      local_2c = FUN_004624a4(pvVar1,param_1,param_2);
    }
    *(undefined4 **)this = local_2c;
    uVar2 = 1;
  }
  else {
    for (local_14 = *(int **)this; param_1 != local_14[1]; local_14 = (int *)*local_14) {
      if (*local_14 == 0) {
        ExceptionList = &local_10;
        pvVar1 = (void *)FUN_00480fe0(0xc);
        local_8 = 1;
        if (pvVar1 == (void *)0x0) {
          local_30 = (undefined4 *)0x0;
        }
        else {
          local_30 = FUN_004624a4(pvVar1,param_1,param_2);
        }
        *local_14 = (int)local_30;
        ExceptionList = local_10;
        return 1;
      }
    }
    uVar2 = 0;
  }
  ExceptionList = local_10;
  return uVar2;
}

