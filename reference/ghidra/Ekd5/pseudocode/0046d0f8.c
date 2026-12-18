/* Ghidra pseudocode, not original source. Address: 0046d0f8 */

undefined4 FUN_0046d0f8(int param_1,uint param_2,uint param_3,int param_4)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *local_24;
  void *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485933;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  if (param_2 == 0x110) {
    ExceptionList = &local_10;
    if (DAT_004b68e8 == (undefined4 *)0x0) {
      ExceptionList = &local_10;
      puVar1 = (undefined4 *)FUN_00480fe0(4);
      local_8 = 0;
      if (puVar1 == (undefined4 *)0x0) {
        local_24 = (undefined4 *)0x0;
      }
      else {
        local_24 = FUN_0040b8c0(puVar1);
      }
      DAT_004b68e8 = local_24;
    }
    local_8 = 0xffffffff;
    FUN_0046254d(DAT_004b68e8,param_1,param_4);
    *(int *)(param_4 + 4) = param_1;
  }
  if ((DAT_004b68e8 == (undefined4 *)0x0) ||
     (iVar2 = FUN_00462650(DAT_004b68e8,param_1,&local_14), iVar2 == 0)) {
    uVar3 = 0;
  }
  else {
    uVar3 = FUN_0046d22e(local_14,param_2,param_3,param_4);
  }
  ExceptionList = local_10;
  return uVar3;
}

