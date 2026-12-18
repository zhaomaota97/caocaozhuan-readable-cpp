/* Ghidra pseudocode, not original source. Address: 004822e0 */

undefined4 __cdecl
FUN_004822e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,int param_6,int param_7)

{
  undefined4 uVar1;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_004877c8;
  puStack_10 = &LAB_00482c08;
  local_14 = ExceptionList;
  DAT_004bcca4 = param_1;
  DAT_004bcca8 = param_3;
  local_8 = 1;
  ExceptionList = &local_14;
  uVar1 = FUN_00480c80(param_2,param_4,param_5,param_6,param_7);
  local_8 = 0xffffffff;
  FUN_004823ca();
  ExceptionList = local_14;
  return uVar1;
}

